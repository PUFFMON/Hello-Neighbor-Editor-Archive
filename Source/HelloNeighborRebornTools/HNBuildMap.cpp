// Not part of the original game. The game's maps rebuilt in the editor from the cooked levels:
//
//   UE4Editor-Cmd.exe HelloNeighborReborn.uproject -run=HNImport -mode=map -hnx=<map>.hnx [-textures=<map>.hbt]
//       [-landscape=<map>.hnl] [-graphs=<graphs of the level Blueprint>]
//
// Every actor of the original level with its class, name, components and values (applied through the engine's property
// loader after the construction scripts ran with the instance's own values), the volumes' brushes, the Matinee data,
// the foliage as real foliage, the landscape as a real landscape, the level Blueprint rebuilt from the bytecode, the
// navigation mesh, and the original's baked lighting: the lightmap textures (the cooked texels and mips, uncompressed),
// every primitive's lightmaps and shadowmaps, the lights' static shadow depth maps, the precomputed light volume,
// precomputed visibility and volume distance field. Cooked native data is read by the engine's own serializers
// (FHnxFile::SerializeCooked).

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "HNBlueprintJob.h"
#include "EngineUtils.h"
#include "AssetRegistryModule.h"
#include "AI/Navigation/RecastNavMesh.h"
#include "Engine/LevelScriptBlueprint.h"
#include "Engine/LevelScriptActor.h"
#include "Engine/LightMapTexture2D.h"
#include "Engine/ShadowMapTexture2D.h"
#include "Engine/Polys.h"
#include "Engine/Brush.h"
#include "Model.h"
#include "PrecomputedLightVolume.h"
#include "Components/BrushComponent.h"
#include "Components/LightComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/ReflectionCaptureComponent.h"
#include "Components/ModelComponent.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Landscape.h"
#include "LandscapeInfo.h"
#include "LandscapeComponent.h"
#include "LandscapeHeightfieldCollisionComponent.h"
#include "LandscapeLayerInfoObject.h"
#include "LandscapeEdit.h"
#include "LandscapeDataAccess.h"
#include "InstancedFoliageActor.h"
#include "InstancedFoliage.h"
#include "FoliageType_InstancedStaticMesh.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNMap, Log, All);

namespace
{
	// Keeps the objects the HNX entries stand for alive through garbage collections (the builders hold plain pointers)
	struct FHNMapReferences : public FGCObject
	{
		FHnxFile& Hnx;
		explicit FHNMapReferences(FHnxFile& InHnx) : Hnx(InHnx) {}
		virtual void AddReferencedObjects(FReferenceCollector& Collector) override
		{
			for (FHnxObject& O : Hnx.Objects)
			{
				if (O.Resolved)
				{
					Collector.AddReferencedObject(O.Resolved);
				}
			}
		}
	};

	bool ReadVector(FHnxFile& Hnx, int32 Obj, const TCHAR* Name, FVector& Out)
	{
		const FHnxObject* O = Hnx.Get(Obj);
		if (!O)
		{
			return false;
		}
		TArray<FHnxTag> Tags;
		Hnx.ParseTags(O->Tags, 0, O->Tags.Num(), Tags);
		const FHnxTag* T = Hnx.FindTag(Tags, Name);
		if (!T || T->Type != TEXT("StructProperty") || T->Size != 12)
		{
			return false;
		}
		const float* F = (const float*)(O->Tags.GetData() + T->ValueOffset);
		Out = FVector(F[0], F[1], F[2]);
		return true;
	}

	bool ReadRotator(FHnxFile& Hnx, int32 Obj, const TCHAR* Name, FRotator& Out)
	{
		FVector V;
		if (!ReadVector(Hnx, Obj, Name, V))
		{
			return false;
		}
		Out = FRotator(V.X, V.Y, V.Z);
		return true;
	}

	UClass* ClassOf(const FHnxObject& O)
	{
		UClass* Class = FindObject<UClass>(nullptr, *O.ClassPath);
		if (!Class && (O.ClassPath.StartsWith(TEXT("/Game/")) || O.ClassPath.StartsWith(TEXT("/Engine/"))))
		{
			Class = LoadObject<UClass>(nullptr, *O.ClassPath);
		}
		return Class;
	}

	// The original's reflection captures: the cooked full HDR capture (the first of the cooked formats, as Windows cooks
	// them: valid, cubemap size, compressed data), given to the component in the editor's own format (what an editor-saved
	// map holds), read by its Serialize
	int32 RestoreReflectionCaptures(FHnxFile& Hnx, int32 CookedOuter, int32& Errors)
	{
		int32 Restored = 0;
		for (int32 c : Hnx.Children(CookedOuter))
		{
			Restored += RestoreReflectionCaptures(Hnx, c, Errors);
			UReflectionCaptureComponent* Capture = Cast<UReflectionCaptureComponent>(Hnx.Get(c)->Resolved);
			if (!Capture)
			{
				continue;
			}
			FMemoryReader R(Hnx.Get(c)->Native);
			uint32 bCooked = 0;
			int32 NumFormats = 0;
			R << bCooked << NumFormats;
			TArray<uint8> FullHDR;
			int32 CubemapSize = 0;
			bool bFound = false;
			if (NumFormats > 0 && !R.IsError())
			{
				int32 NameIndex = 0, NameNumber = 0;
				uint32 bValid = 0;
				R << NameIndex << NameNumber << bValid;
				if (bValid)
				{
					R << CubemapSize << FullHDR;
					bFound = true;
				}
			}
			if (R.IsError() || !bCooked || !bFound)
			{
				UE_LOG(LogHNMap, Warning, TEXT("%s: no cooked capture data"), *Capture->GetPathName());
				continue;
			}
			// not cooked, version, end offset, valid, cubemap size, compressed captured data
			TArray<uint8> Editor;
			FMemoryWriter W(Editor);
			uint32 bNotCooked = 0, bValid = 1;
			FGuid Version(0x0c669396, 0x9cb849ae, 0x9f4120ff, 0x5812f4d2);
			W << bNotCooked << Version;
			const int32 EndAt = W.Tell();
			int32 End = 0;
			W << End << bValid << CubemapSize << FullHDR;
			End = 12 + W.Tell();   // (SerializeCooked puts 12 bytes before these)
			W.Seek(EndAt);
			W << End;
			int32 Remaining = 0;
			if (!Hnx.SerializeCookedData(Capture, Editor, Remaining) || Remaining != 0 || !Capture->GetFullHDRData())
			{
				UE_LOG(LogHNMap, Error, TEXT("%s: the capture cannot be restored"), *Capture->GetPathName());
				Errors++;
				continue;
			}
			Restored++;
		}
		return Restored;
	}

	// Maps the cooked subobjects of an object (an actor's components and their subobjects) to the existing ones by name
	void MapSubobjects(FHnxFile& Hnx, int32 CookedOuter, UObject* Outer)
	{
		for (int32 c : Hnx.Children(CookedOuter))
		{
			FHnxObject& O = *Hnx.Get(c);
			UObject* Sub = O.Resolved ? O.Resolved : StaticFindObjectFast(UObject::StaticClass(), Outer, FName(*O.Name));
			if (Sub)
			{
				Hnx.SetResolved(c, Sub);
				MapSubobjects(Hnx, c, Sub);
			}
		}
	}

	// Creates the cooked subobjects (outers first) that the editor's object does not have: components added in the
	// editor or by construction scripts under other names, brush models, body setups, Matinee data
	void CreateMissingSubobjects(FHnxFile& Hnx, int32 CookedOuter, UObject* Outer, TArray<int32>& Created, int32& Errors)
	{
		for (int32 c : Hnx.Children(CookedOuter))
		{
			FHnxObject& O = *Hnx.Get(c);
			UObject* Sub = O.Resolved;
			if (!Sub)
			{
				UClass* Class = ClassOf(O);
				if (!Class)
				{
					UE_LOG(LogHNMap, Error, TEXT("%s: class %s not found"), *O.Path, *O.ClassPath);
					Errors++;
					continue;
				}
				Sub = NewObject<UObject>(Outer, Class, FName(*O.Name), RF_Transactional | (EObjectFlags)(O.Flags & RF_Public));
				Hnx.SetResolved(c, Sub);
				Created.Add(c);
			}
			CreateMissingSubobjects(Hnx, c, Sub, Created, Errors);
		}
	}

	void ApplySubobjects(FHnxFile& Hnx, int32 CookedOuter)
	{
		for (int32 c : Hnx.Children(CookedOuter))
		{
			if (UObject* Sub = Hnx.Get(c)->Resolved)
			{
				ApplySubobjects(Hnx, c);
				Hnx.ApplyTags(c, Sub);
			}
		}
	}

	struct FBakedLightingStats
	{
		int32 Meshes, MeshLightMaps, MeshShadowMaps, Lights, DepthMaps, Failed;
		FBakedLightingStats() : Meshes(0), MeshLightMaps(0), MeshShadowMaps(0), Lights(0), DepthMaps(0), Failed(0) {}
	};

	// The original level's baked lighting on the components of an object: lightmaps and shadowmaps of static mesh
	// components (with instanced ones: their instances), static shadow depth maps of lights. The light GUIDs these refer
	// to and the components' lighting values are among the tagged properties applied before.
	void ApplyBakedLighting(FHnxFile& Hnx, int32 CookedOuter, FBakedLightingStats& Stats)
	{
		for (int32 c : Hnx.Children(CookedOuter))
		{
			UObject* Sub = Hnx.Get(c)->Resolved;
			if (!Sub)
			{
				continue;
			}
			ApplyBakedLighting(Hnx, c, Stats);
			int32 Remaining = 0;
			bool bOk = true;
			if (UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(Sub))
			{
				bOk = Hnx.SerializeCooked(c, Mesh, Remaining);
				Stats.Meshes++;
				for (const FStaticMeshComponentLODInfo& LOD : Mesh->LODData)
				{
					Stats.MeshLightMaps += LOD.LightMap ? 1 : 0;
					Stats.MeshShadowMaps += LOD.ShadowMap ? 1 : 0;
				}
				Mesh->MarkRenderStateDirty();
			}
			else if (ULightComponent* Light = Cast<ULightComponent>(Sub))
			{
				BeginReleaseResource(&Light->StaticShadowDepthMap);
				FlushRenderingCommands();
				bOk = Hnx.SerializeCooked(c, Light, Remaining);
				if (Light->HasStaticShadowing() && !Light->HasStaticLighting())
				{
					BeginInitResource(&Light->StaticShadowDepthMap);
				}
				Stats.Lights++;
				Stats.DepthMaps += Light->StaticShadowDepthMap.Data.ShadowMapSizeX > 0 ? 1 : 0;
				Light->MarkRenderStateDirty();
			}
			else
			{
				continue;
			}
			if (!bOk || Remaining != 0)
			{
				UE_LOG(LogHNMap, Error, TEXT("Baked lighting of %s: %s"), *Sub->GetPathName(),
					bOk ? *FString::Printf(TEXT("%d bytes not read"), Remaining) : TEXT("cannot be read"));
				Stats.Failed++;
			}
		}
	}

	// The polygons of a brush (what the editor shows and edits) from its BSP: one polygon per node, with its surface's
	// base, normal, texture vectors, material and flags
	int32 BuildBrushPolys(UModel* Model)
	{
		Model->Polys = NewObject<UPolys>(Model, NAME_None, RF_Transactional);
		for (int32 n = 0; n < Model->Nodes.Num(); n++)
		{
			const FBspNode& Node = Model->Nodes[n];
			if (Node.NumVertices < 3 || !Model->Surfs.IsValidIndex(Node.iSurf))
			{
				continue;
			}
			const FBspSurf& Surf = Model->Surfs[Node.iSurf];
			FPoly Poly;
			Poly.Init();
			for (int32 v = 0; v < Node.NumVertices; v++)
			{
				Poly.Vertices.Add(Model->Points[Model->Verts[Node.iVertPool + v].pVertex]);
			}
			Poly.Base = Model->Points.IsValidIndex(Surf.pBase) ? Model->Points[Surf.pBase] : Poly.Vertices[0];
			Poly.Normal = Model->Vectors.IsValidIndex(Surf.vNormal) ? Model->Vectors[Surf.vNormal] : FVector(Node.Plane);
			Poly.TextureU = Model->Vectors.IsValidIndex(Surf.vTextureU) ? Model->Vectors[Surf.vTextureU] : FVector::ZeroVector;
			Poly.TextureV = Model->Vectors.IsValidIndex(Surf.vTextureV) ? Model->Vectors[Surf.vTextureV] : FVector::ZeroVector;
			Poly.Material = Surf.Material;
			Poly.PolyFlags = Surf.PolyFlags;
			Poly.iLink = Model->Polys->Element.Num();
			Poly.iBrushPoly = INDEX_NONE;
			Model->Polys->Element.Add(Poly);
		}
		return Model->Polys->Element.Num();
	}

	// Removes the nodes a new Blueprint starts with (event placeholders)
	void RemoveAllNodes(UBlueprint* BP)
	{
		for (UEdGraph* Graph : BP->UbergraphPages)
		{
			TArray<UEdGraphNode*> Existing = Graph->Nodes;
			for (UEdGraphNode* N : Existing)
			{
				FBlueprintEditorUtils::RemoveNode(BP, N, true);
			}
		}
	}
}

// The original's lightmap, sky occlusion and shadowmap textures, in the map package with their original names: the
// cooked texels and mip chain as the source (uncompressed, mips kept), so what the game sampled is what the editor shows
int32 UHNImportCommandlet::BuildBakedTextures(FHnxFile& Hnx, UPackage* Package, const FString& File)
{
	TArray<uint8> Bytes;
	if (!FFileHelper::LoadFileToArray(Bytes, *File))
	{
		UE_LOG(LogHNMap, Error, TEXT("Cannot read %s"), *File);
		Errors++;
		return 0;
	}
	FMemoryReader Ar(Bytes);
	uint8 Magic[4];
	Ar.Serialize(Magic, 4);
	int32 Count = 0;
	Ar << Count;
	if (FMemory::Memcmp(Magic, "HBT1", 4) != 0 || Count < 0)
	{
		UE_LOG(LogHNMap, Error, TEXT("%s is not a baked texture file"), *File);
		Errors++;
		return 0;
	}
	int32 Built = 0;
	for (int32 t = 0; t < Count && !Ar.IsError(); t++)
	{
		FString Name, ClassName, Format;
		uint32 LightmapFlags = 0;
		int32 NumMips = 0;
		Ar << Name << ClassName << LightmapFlags << Format << NumMips;
		TArray<uint8> Data;
		int32 SizeX = 0, SizeY = 0;
		for (int32 m = 0; m < NumMips && !Ar.IsError(); m++)
		{
			int32 W = 0, H = 0, Len = 0;
			Ar << W << H << Len;
			if (m == 0)
			{
				SizeX = W;
				SizeY = H;
			}
			const int32 Start = Data.Num();
			Data.AddUninitialized(Len);
			Ar.Serialize(Data.GetData() + Start, Len);
		}
		if (Ar.IsError())
		{
			break;
		}
		const int32 Index = Hnx.FindIndex(Package->GetName() + TEXT(".") + Name);
		const FHnxObject* O = Hnx.Get(Index);
		UClass* Class = ClassName == TEXT("LightMapTexture2D") ? ULightMapTexture2D::StaticClass() : UShadowMapTexture2D::StaticClass();
		UTexture2D* Texture = NewObject<UTexture2D>(Package, Class, FName(*Name), O ? (EObjectFlags)(O->Flags & (RF_Public | RF_Standalone)) : RF_NoFlags);
		if (O)
		{
			Hnx.SetResolved(Index, Texture);
			Hnx.ApplyTags(Index, Texture);
		}
		else
		{
			UE_LOG(LogHNMap, Error, TEXT("%s: no cooked object"), *Name);
			Errors++;
		}
		Texture->Source.Init(SizeX, SizeY, 1, NumMips, TSF_BGRA8, Data.GetData());
		Texture->MipGenSettings = TMGS_LeaveExistingMips;
		Texture->CompressionNone = true;
		if (ULightMapTexture2D* LightMap = Cast<ULightMapTexture2D>(Texture))
		{
			LightMap->LightmapFlags = (ELightMapFlags)LightmapFlags;
		}
		Texture->PostEditChange();
		Built++;
	}
	if (Ar.IsError() || Built != Count)
	{
		UE_LOG(LogHNMap, Error, TEXT("%s: %d of %d textures read"), *File, Built, Count);
		Errors++;
	}
	UE_LOG(LogHNMap, Display, TEXT("Baked lighting textures: %d"), Built);
	return Built;
}

// The landscape as a real, editable landscape: the original's transform, component layout, 16-bit heights, paint layers
// with their weights and material (HNL from ue4dec landscape-export), its values, and its components' baked lighting
ALandscape* UHNImportCommandlet::BuildLandscape(FHnxFile& Hnx, UWorld* World, int32 CookedLandscape, const FString& DataFile)
{
	TArray<uint8> Bytes;
	if (!FFileHelper::LoadFileToArray(Bytes, *DataFile))
	{
		UE_LOG(LogHNMap, Error, TEXT("Cannot read %s"), *DataFile);
		Errors++;
		return nullptr;
	}
	FMemoryReader Ar(Bytes);
	uint8 Magic[4];
	Ar.Serialize(Magic, 4);
	int32 MinX, MinY, VertsX, VertsY, ComponentQuads, NumSubsections, SubsectionQuads, MaxLOD, Falloff;
	float LODDistance;
	double Loc[3], Rot[3], Scale[3];
	Ar << MinX << MinY << VertsX << VertsY << ComponentQuads << NumSubsections << SubsectionQuads << MaxLOD << Falloff << LODDistance;
	for (int32 i = 0; i < 3; i++) Ar << Loc[i];
	for (int32 i = 0; i < 3; i++) Ar << Rot[i];
	for (int32 i = 0; i < 3; i++) Ar << Scale[i];
	FString ActorName, GuidText, MaterialPath;
	Ar << ActorName << GuidText << MaterialPath;
	int32 NumComponents = 0;
	Ar << NumComponents;
	TSet<FIntPoint> Present;
	for (int32 i = 0; i < NumComponents; i++)
	{
		int32 X, Y;
		Ar << X << Y;
		Present.Add(FIntPoint(X, Y));
	}
	int32 NumLayers = 0;
	Ar << NumLayers;
	TArray<FString> LayerNames, LayerInfoPaths;
	for (int32 i = 0; i < NumLayers; i++)
	{
		FString N, P;
		Ar << N << P;
		LayerNames.Add(N);
		LayerInfoPaths.Add(P);
	}
	TArray<uint16> Heights;
	Heights.SetNumUninitialized(VertsX * VertsY);
	Ar.Serialize(Heights.GetData(), Heights.Num() * sizeof(uint16));
	TArray<FLandscapeImportLayerInfo> Layers;
	for (int32 i = 0; i < NumLayers; i++)
	{
		FLandscapeImportLayerInfo Info;
		Info.LayerName = FName(*LayerNames[i]);
		Info.LayerInfo = LoadObject<ULandscapeLayerInfoObject>(nullptr, *LayerInfoPaths[i]);
		Info.LayerData.SetNumUninitialized(VertsX * VertsY);
		Ar.Serialize(Info.LayerData.GetData(), Info.LayerData.Num());
		if (!Info.LayerInfo)
		{
			UE_LOG(LogHNMap, Error, TEXT("Layer info %s not found"), *LayerInfoPaths[i]);
			Errors++;
		}
		Layers.Add(Info);
	}
	if (Ar.IsError() || MinX != 0 || MinY != 0 || FMemory::Memcmp(Magic, "HNL1", 4) != 0)
	{
		UE_LOG(LogHNMap, Error, TEXT("%s is not valid landscape data"), *DataFile);
		Errors++;
		return nullptr;
	}

	FActorSpawnParameters Params;
	Params.Name = FName(*ActorName);
	Params.OverrideLevel = World->PersistentLevel;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector Location(Loc[0], Loc[1], Loc[2]);
	const FRotator Rotation(Rot[0], Rot[1], Rot[2]);
	ALandscape* Landscape = World->SpawnActor<ALandscape>(ALandscape::StaticClass(), Location, Rotation, Params);
	Landscape->SetActorRelativeScale3D(FVector(Scale[0], Scale[1], Scale[2]));
	Landscape->LandscapeMaterial = LoadObject<UMaterialInterface>(nullptr, *MaterialPath);
	FGuid Guid;
	if (!FGuid::Parse(GuidText, Guid))
	{
		Guid = FGuid::NewGuid();
	}
	// (4.12 takes the vertex rectangle; the components are NumSubsections x SubsectionQuads quads, the weights as painted)
	check(ComponentQuads == NumSubsections * SubsectionQuads);
	Landscape->Import(Guid, 0, 0, VertsX - 1, VertsY - 1, NumSubsections, SubsectionQuads, Heights.GetData(), TEXT(""), Layers, ELandscapeImportAlphamapType::Additive);
	ULandscapeInfo* Info = Landscape->GetLandscapeInfo();
	if (Info)
	{
		Info->UpdateLayerInfoMap(Landscape);
	}

	// components the game's landscape does not have
	TArray<ULandscapeComponent*> Components = Landscape->LandscapeComponents;
	int32 Removed = 0;
	for (ULandscapeComponent* Component : Components)
	{
		if (Present.Contains(FIntPoint(Component->SectionBaseX, Component->SectionBaseY)))
		{
			continue;
		}
		if (ULandscapeHeightfieldCollisionComponent* Collision = Component->CollisionComponent.Get())
		{
			Landscape->CollisionComponents.Remove(Collision);
			Collision->DestroyComponent();
		}
		Landscape->LandscapeComponents.Remove(Component);
		Component->DestroyComponent();
		Removed++;
	}
	ULandscapeInfo::RecreateLandscapeInfo(World, true);

	// the original's values (not the ones naming its components and textures, which are the landscape's own now)
	Hnx.SetResolved(CookedLandscape, Landscape);
	TArray<FString> Values = Hnx.TagNames(CookedLandscape);
	static const TCHAR* Own[] = { TEXT("LandscapeComponents"), TEXT("CollisionComponents"), TEXT("RootComponent"), TEXT("LandscapeGuid"),
		TEXT("ComponentSizeQuads"), TEXT("SubsectionSizeQuads"), TEXT("NumSubsections"), TEXT("SplineComponent") };
	for (const TCHAR* N : Own)
	{
		Values.Remove(N);
	}
	Hnx.ApplyTags(CookedLandscape, Landscape, Values);

	// the components the original retopologized: their XY offsets (the collision of such a component is a mesh, made again
	// here with the rest; the original's collision mip levels are the values just applied)
	int32 NumXYOffsets = 0;
	if (!Ar.AtEnd())
	{
		Ar << NumXYOffsets;
	}
	if (NumXYOffsets > 0)
	{
		FLandscapeEditDataInterface Edit(Landscape->GetLandscapeInfo());
		for (int32 i = 0; i < NumXYOffsets; i++)
		{
			int32 X, Y, Vertices;
			Ar << X << Y << Vertices;
			TArray<uint16> Raw;
			Raw.SetNumUninitialized(Vertices * Vertices * 2);
			Ar.Serialize(Raw.GetData(), Raw.Num() * sizeof(uint16));
			TArray<FVector2D> Offsets;
			Offsets.SetNumUninitialized(Vertices * Vertices);
			for (int32 v = 0; v < Offsets.Num(); v++)
			{
				Offsets[v] = FVector2D((Raw[v * 2] - 32768.0f) * LANDSCAPE_XYOFFSET_SCALE, (Raw[v * 2 + 1] - 32768.0f) * LANDSCAPE_XYOFFSET_SCALE);
			}
			Edit.SetXYOffsetData(X, Y, X + Vertices - 1, Y + Vertices - 1, Offsets.GetData(), 0);
		}
		Edit.Flush();
		for (ULandscapeComponent* Component : Landscape->LandscapeComponents)
		{
			if (Component->XYOffsetmapTexture)
			{
				Component->UpdateCachedBounds();
				Component->UpdateComponentToWorld();
			}
		}
		Landscape->RecreateCollisionComponents();
		UE_LOG(LogHNMap, Display, TEXT("Landscape XY offsets: %d components"), NumXYOffsets);
	}

	// each component's baked lighting: the original component at the same section base, with its lighting values
	TMap<FIntPoint, int32> Original;
	for (int32 c : Hnx.Children(CookedLandscape))
	{
		const FHnxObject& O = *Hnx.Get(c);
		if (O.ClassPath != TEXT("/Script/Landscape.LandscapeComponent"))
		{
			continue;
		}
		TArray<FHnxTag> Tags;
		Hnx.ParseTags(O.Tags, 0, O.Tags.Num(), Tags);
		const FHnxTag* X = Hnx.FindTag(Tags, TEXT("SectionBaseX"));
		const FHnxTag* Y = Hnx.FindTag(Tags, TEXT("SectionBaseY"));
		Original.Add(FIntPoint(X ? Hnx.Int32At(O.Tags, X->ValueOffset) : 0, Y ? Hnx.Int32At(O.Tags, Y->ValueOffset) : 0), c);
	}
	TArray<FString> LightingValues;
	LightingValues.Add(TEXT("VisibilityId"));
	LightingValues.Add(TEXT("IrrelevantLights"));
	LightingValues.Add(TEXT("bHasCachedStaticLighting"));
	LightingValues.Add(TEXT("StateId"));
	LightingValues.Add(TEXT("LightmassSettings"));
	LightingValues.Add(TEXT("StaticLightingResolution"));
	int32 Applied = 0, LightMaps = 0, ShadowMaps = 0, BoundsDiffer = 0;
	for (ULandscapeComponent* Component : Landscape->LandscapeComponents)
	{
		const int32* Found = Original.Find(FIntPoint(Component->SectionBaseX, Component->SectionBaseY));
		if (!Found)
		{
			UE_LOG(LogHNMap, Error, TEXT("No original landscape component at %d,%d"), Component->SectionBaseX, Component->SectionBaseY);
			Errors++;
			continue;
		}
		const FHnxObject& O = *Hnx.Get(*Found);
		// the heights must be the original's for its lighting to fit: compare the component bounds
		TArray<FHnxTag> Tags;
		Hnx.ParseTags(O.Tags, 0, O.Tags.Num(), Tags);
		if (const FHnxTag* Box = Hnx.FindTag(Tags, TEXT("CachedLocalBox")))
		{
			const float* F = (const float*)(O.Tags.GetData() + Box->ValueOffset);
			const FBox OriginalBox(FVector(F[0], F[1], F[2]), FVector(F[3], F[4], F[5]));
			if (OriginalBox.Min != Component->CachedLocalBox.Min || OriginalBox.Max != Component->CachedLocalBox.Max)
			{
				UE_LOG(LogHNMap, Error, TEXT("%s: bounds %s differ from the original's %s"), *Component->GetName(),
					*Component->CachedLocalBox.ToString(), *OriginalBox.ToString());
				BoundsDiffer++;
				Errors++;
			}
		}
		Hnx.ApplyTags(*Found, Component, LightingValues);
		int32 Remaining = 0;
		if (!Hnx.ReadNative(*Found, [Component](FArchive& A) { A << Component->LightMap; A << Component->ShadowMap; }, Remaining))
		{
			UE_LOG(LogHNMap, Error, TEXT("Baked lighting of %s cannot be read"), *O.Path);
			Errors++;
			continue;
		}
		LightMaps += Component->LightMap ? 1 : 0;
		ShadowMaps += Component->ShadowMap ? 1 : 0;
		Component->MarkRenderStateDirty();
		Applied++;
	}
	UE_LOG(LogHNMap, Display, TEXT("Landscape %s: %dx%d vertices, %d components (%d removed), %d paint layers, material %s; baked lighting on %d components (%d lightmaps, %d shadowmaps), %d with other bounds than the original"),
		*Landscape->GetName(), VertsX, VertsY, Landscape->LandscapeComponents.Num(), Removed, NumLayers,
		Landscape->LandscapeMaterial ? *Landscape->LandscapeMaterial->GetPathName() : TEXT("none"), Applied, LightMaps, ShadowMaps, BoundsDiffer);
	if (Landscape->LandscapeComponents.Num() != NumComponents)
	{
		UE_LOG(LogHNMap, Error, TEXT("Expected %d landscape components"), NumComponents);
		Errors++;
	}
	return Landscape;
}

// The foliage as real, paintable foliage: the original's foliage types (with their settings), and per type a component
// with the original instances. The components then get the original's instance data, cluster tree and baked lighting.
AInstancedFoliageActor* UHNImportCommandlet::BuildFoliage(FHnxFile& Hnx, UWorld* World, int32 CookedFoliage)
{
	const FHnxObject& FO = *Hnx.Get(CookedFoliage);
	FActorSpawnParameters Params;
	Params.Name = FName(*FO.Name);
	Params.OverrideLevel = World->PersistentLevel;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AInstancedFoliageActor* IFA = World->SpawnActor<AInstancedFoliageActor>(AInstancedFoliageActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
	Hnx.SetResolved(CookedFoliage, IFA);
	MapSubobjects(Hnx, CookedFoliage, IFA);

	// the foliage types (objects of the foliage actor)
	TMap<UStaticMesh*, UFoliageType_InstancedStaticMesh*> TypeOfMesh;
	for (int32 c : Hnx.Children(CookedFoliage))
	{
		FHnxObject& O = *Hnx.Get(c);
		if (O.ClassPath != TEXT("/Script/Foliage.FoliageType_InstancedStaticMesh"))
		{
			continue;
		}
		UFoliageType_InstancedStaticMesh* Type = NewObject<UFoliageType_InstancedStaticMesh>(IFA, FName(*O.Name), RF_Transactional);
		Hnx.SetResolved(c, Type);
		Hnx.ApplyTags(c, Type);
		TypeOfMesh.Add(Type->Mesh, Type);
	}

	int32 Instances = 0, Components = 0, LightMaps = 0;
	for (int32 c : Hnx.Children(CookedFoliage))
	{
		FHnxObject& O = *Hnx.Get(c);
		if (!O.ClassPath.EndsWith(TEXT("InstancedStaticMeshComponent")))
		{
			continue;
		}
		UStaticMesh* Mesh = Cast<UStaticMesh>(Hnx.Resolve(Hnx.ObjectTag(c, TEXT("StaticMesh"))));
		UFoliageType_InstancedStaticMesh** Type = TypeOfMesh.Find(Mesh);
		if (!Type)
		{
			UE_LOG(LogHNMap, Error, TEXT("%s: no foliage type for %s"), *O.Path, Mesh ? *Mesh->GetPathName() : TEXT("no mesh"));
			Errors++;
			continue;
		}
		// the original instances, in their order, from the cooked component
		UHierarchicalInstancedStaticMeshComponent* Original = NewObject<UHierarchicalInstancedStaticMeshComponent>(GetTransientPackage(), ClassOf(O));
		int32 Remaining = 0;
		if (!Hnx.SerializeCooked(c, Original, Remaining) || Remaining != 0)
		{
			UE_LOG(LogHNMap, Error, TEXT("%s: the instances cannot be read"), *O.Path);
			Errors++;
			continue;
		}
		FFoliageMeshInfo* Info = IFA->AddMesh(*Type);
		for (const FInstancedStaticMeshInstanceData& Data : Original->PerInstanceSMData)
		{
			const FTransform T(Data.Transform);
			FFoliageInstance Instance;
			Instance.Location = T.GetLocation();
			Instance.Rotation = T.Rotator();
			Instance.PreAlignRotation = Instance.Rotation;
			Instance.DrawScale3D = T.GetScale3D();
			Info->AddInstance(IFA, *Type, Instance);
			Instances++;
		}
		// the component: the original's name, values, instance data, cluster tree and lightmaps
		UHierarchicalInstancedStaticMeshComponent* Component = Info->Component;
		if (Component->GetFName() != FName(*O.Name) && !StaticFindObjectFast(nullptr, Component->GetOuter(), FName(*O.Name)))
		{
			Component->Rename(*O.Name, nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
		}
		Hnx.SetResolved(c, Component);
		TArray<FString> Values = Hnx.TagNames(c);
		Values.Remove(TEXT("AttachParent"));
		Hnx.ApplyTags(c, Component, Values);
		Component->UnregisterComponent();
		if (!Hnx.SerializeCooked(c, Component, Remaining) || Remaining != 0 || Component->PerInstanceSMData.Num() != Info->Instances.Num())
		{
			UE_LOG(LogHNMap, Error, TEXT("%s: the original instance data does not fit"), *O.Path);
			Errors++;
		}
		Component->RegisterComponent();
		// the cluster tree as the editor keeps it (a cooked component has no instance reorder table, and the instances
		// added above left unbuilt bounds: the editor rebuilt the tree every time the map was loaded). The instances and
		// their lightmap coordinates stay the original's.
		if (Component->InstanceReorderTable.Num() != Component->PerInstanceSMData.Num() || Component->NumBuiltInstances != Component->PerInstanceSMData.Num() ||
			Component->UnbuiltInstanceBoundsList.Num() > 0)
		{
			Component->BuildTree();
		}
		for (const FStaticMeshComponentLODInfo& LOD : Component->LODData)
		{
			LightMaps += LOD.LightMap ? 1 : 0;
		}
		Components++;
	}
	UE_LOG(LogHNMap, Display, TEXT("Foliage %s: %d types, %d components, %d instances, %d lightmaps"), *IFA->GetName(), TypeOfMesh.Num(), Components, Instances, LightMaps);
	return IFA;
}

int32 UHNImportCommandlet::BuildMap(FHnxFile& Hnx, const FString& TexturesFile, const FString& LandscapeFile)
{
	FHNMapReferences References(Hnx);

	// the cooked world and its level
	int32 CookedWorld = 0;
	for (int32 i = 1; i <= Hnx.Objects.Num() && !CookedWorld; i++)
	{
		const FHnxObject& O = *Hnx.Get(i);
		CookedWorld = O.Kind == 1 && O.Outer == 0 && O.ClassPath == TEXT("/Script/Engine.World") ? i : 0;
	}
	int32 CookedLevel = 0;
	for (int32 c : CookedWorld ? Hnx.Children(CookedWorld) : TArray<int32>())
	{
		CookedLevel = Hnx.Get(c)->ClassPath == TEXT("/Script/Engine.Level") ? c : CookedLevel;
	}
	if (!CookedLevel)
	{
		UE_LOG(LogHNMap, Error, TEXT("The HNX file has no world"));
		Errors++;
		return 0;
	}
	const FHnxObject& WO = *Hnx.Get(CookedWorld);
	FString PackageName;
	WO.Path.Split(TEXT("."), &PackageName, nullptr);
	const FString WorldName = WO.Name;

	// a new map
	UPackage* Package = NewAssetPackage(PackageName, WorldName);
	UWorld* World = UWorld::CreateWorld(EWorldType::Editor, false, FName(*WorldName), Package);
	World->SetFlags(RF_Public | RF_Standalone);
	GEditor->GetEditorWorldContext().SetCurrentWorld(World);
	GWorld = World;
	ULevel* Level = World->PersistentLevel;
	Hnx.SetResolved(CookedWorld, World);
	Hnx.SetResolved(CookedLevel, Level);

	if (!TexturesFile.IsEmpty())
	{
		BuildBakedTextures(Hnx, Package, TexturesFile);
	}

	// the cooked level's actor list (its order), then its URL and its model (ULevel::Serialize)
	TArray<int32> CookedActors;
	int32 CookedModel = 0;
	{
		const FHnxObject& LO = *Hnx.Get(CookedLevel);
		FMemoryReader Ar(LO.Native);
		// UE 4.13 serializes the actors as a TArray (FReleaseObjectVersion::LevelTransArrayConvertedToTArray); 4.12's
		// TTransArray wrote its owner first
		int32 Count = 0;
		Ar << Count;
		for (int32 i = 0; i < Count && !Ar.IsError(); i++)
		{
			int32 Index = 0;
			Ar << Index;
			CookedActors.Add(Index);
		}
		FURL URL;
		Ar << URL;
		Ar << CookedModel;
		if (Ar.IsError() || !Hnx.Get(CookedModel) || Hnx.Get(CookedModel)->ClassPath != TEXT("/Script/Engine.Model"))
		{
			UE_LOG(LogHNMap, Error, TEXT("The level's model cannot be found in its data"));
			Errors++;
			CookedModel = 0;
		}
	}
	// the level's BSP: a cooked level keeps the model its brushes made (nodes, surfaces, vertices, render data) and the
	// model components that draw it, with their baked lighting, but not the brushes. The model is read into the level's
	// own below; the components are made here (read from the cooked ones below)
	int32 CookedLevelScriptActor = 0, CookedLandscape = 0, CookedFoliage = 0;
	TArray<TPair<int32, UModelComponent*>> CookedModelComponents;
	for (int32 c : Hnx.Children(CookedLevel))
	{
		const FHnxObject& CO = *Hnx.Get(c);
		if (CO.ClassPath == TEXT("/Script/Engine.Model"))
		{
			Hnx.SetResolved(c, Level->Model);
		}
		else if (CO.ClassPath == TEXT("/Script/Engine.ModelComponent"))
		{
			UModelComponent* MC = NewObject<UModelComponent>(Level, FName(*CO.Name), RF_Transactional);
			Hnx.SetResolved(c, MC);
			CookedModelComponents.Add(TPairInitializer<int32, UModelComponent*>(c, MC));
		}
	}

	// ---- actors, spawned with their construction deferred
	struct FSpawn { int32 Cooked; AActor* Actor; FTransform Transform; };
	TArray<FSpawn> Spawned;
	TArray<int32> Placed;
	for (int32 a : CookedActors)
	{
		FHnxObject* O = Hnx.Get(a);
		if (!O || O->Resolved)
		{
			continue;
		}
		// the level script actor: an instance of the level's own Blueprint class (made with the level Blueprint below)
		if (O->ClassPath.StartsWith(PackageName + TEXT(".")))
		{
			CookedLevelScriptActor = a;
			continue;
		}
		UClass* Class = ClassOf(*O);
		if (!Class || !Class->IsChildOf(AActor::StaticClass()))
		{
			UE_LOG(LogHNMap, Error, TEXT("%s: actor class %s not found"), *O->Name, *O->ClassPath);
			Errors++;
			continue;
		}
		if (Class->IsChildOf(AWorldSettings::StaticClass()))
		{
			// (with the original's name: WorldSettings_1 in most maps)
			AWorldSettings* WorldSettings = World->GetWorldSettings();
			if (WorldSettings->GetFName() != FName(*O->Name) && !StaticFindObjectFast(nullptr, Level, FName(*O->Name)))
			{
				WorldSettings->Rename(*O->Name, nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
			}
			Hnx.SetResolved(a, World->GetWorldSettings());
			MapSubobjects(Hnx, a, World->GetWorldSettings());
			Placed.Add(a);
			continue;
		}
		if (Class->IsChildOf(ALevelScriptActor::StaticClass()))
		{
			CookedLevelScriptActor = a;
			continue;
		}
		if (Class->IsChildOf(ALandscape::StaticClass()))
		{
			CookedLandscape = a;
			continue;
		}
		if (Class->IsChildOf(AInstancedFoliageActor::StaticClass()))
		{
			CookedFoliage = a;
			continue;
		}
		// one the editor's world made already (navigation data)
		if (AActor* Existing = FindObject<AActor>(Level, *O->Name))
		{
			if (Existing->GetClass() == Class)
			{
				Hnx.SetResolved(a, Existing);
				MapSubobjects(Hnx, a, Existing);
				Placed.Add(a);
				continue;
			}
			UE_LOG(LogHNMap, Error, TEXT("%s: the name is taken by a %s"), *O->Name, *Existing->GetClass()->GetName());
			Errors++;
			continue;
		}
		const int32 Root = Hnx.ObjectTag(a, TEXT("RootComponent"));
		FVector Location(0, 0, 0), Scale(1, 1, 1);
		FRotator Rotation(0, 0, 0);
		ReadVector(Hnx, Root, TEXT("RelativeLocation"), Location);
		ReadRotator(Hnx, Root, TEXT("RelativeRotation"), Rotation);
		ReadVector(Hnx, Root, TEXT("RelativeScale3D"), Scale);
		FActorSpawnParameters Params;
		Params.Name = FName(*O->Name);
		Params.OverrideLevel = Level;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		Params.bNoFail = true;
		Params.bDeferConstruction = true;
		AActor* Actor = World->SpawnActor(Class, &Location, &Rotation, Params);
		if (!Actor)
		{
			UE_LOG(LogHNMap, Error, TEXT("Could not spawn %s (%s)"), *O->Name, *O->ClassPath);
			Errors++;
			continue;
		}
		Hnx.SetResolved(a, Actor);
		MapSubobjects(Hnx, a, Actor);
		FSpawn S;
		S.Cooked = a;
		S.Actor = Actor;
		S.Transform = FTransform(Rotation, Location, Scale);
		Spawned.Add(S);
		Placed.Add(a);
	}

	// the construction scripts run with the instances' own values (the variables of the game's classes and Blueprints;
	// references to components their construction makes resolve later)
	Hnx.bQuiet = true;
	for (const FSpawn& S : Spawned)
	{
		TArray<FString> Values;
		const TArray<FString> Cooked = Hnx.TagNames(S.Cooked);
		for (TFieldIterator<UProperty> It(S.Actor->GetClass()); It; ++It)
		{
			UClass* Owner = It->GetOwnerClass();
			const bool bGame = Owner && (Owner->ClassGeneratedBy || Owner->GetOutermost()->GetName() == TEXT("/Script/HelloNeighborReborn"));
			if (bGame && Cooked.Contains(It->GetName()))
			{
				Values.Add(It->GetName());
			}
		}
		if (Values.Num() > 0)
		{
			Hnx.ApplyTags(S.Cooked, S.Actor, Values);
		}
	}
	Hnx.bQuiet = false;
	Hnx.ForgetFailedResolves();
	for (const FSpawn& S : Spawned)
	{
		S.Actor->FinishSpawning(S.Transform);
		MapSubobjects(Hnx, S.Cooked, S.Actor);
		// editor labels are not in cooked levels; the editor makes object names from labels, so the name is the label
		// (set as a value: SetActorLabel would run the construction script again, replacing the components)
		static UStrProperty* LabelProperty = FindField<UStrProperty>(AActor::StaticClass(), TEXT("ActorLabel"));
		if (LabelProperty)
		{
			LabelProperty->SetPropertyValue_InContainer(S.Actor, S.Actor->GetName());
		}
	}

	// ---- components and other subobjects: the original's set
	TArray<int32> Created;
	for (int32 a : Placed)
	{
		CreateMissingSubobjects(Hnx, a, Hnx.Get(a)->Resolved, Created, Errors);
	}
	TSet<UObject*> Mapped;
	for (const FHnxObject& O : Hnx.Objects)
	{
		if (O.Resolved)
		{
			Mapped.Add(O.Resolved);
		}
	}
	int32 Destroyed = 0;
	for (const FSpawn& S : Spawned)
	{
		TInlineComponentArray<UActorComponent*> Components;
		S.Actor->GetComponents(Components);
		for (UActorComponent* C : Components)
		{
			// what a construction script made that the original instance does not have (editor-only components, such
			// as sprites, are not in cooked levels)
			if (!Mapped.Contains(C) && C->CreationMethod != EComponentCreationMethod::Native && !C->IsEditorOnly())
			{
				UE_LOG(LogHNMap, Display, TEXT("%s: %s is not in the original"), *S.Actor->GetName(), *C->GetName());
				C->DestroyComponent();
				Destroyed++;
			}
		}
	}

	// ---- the original's values (references between actors resolve now that all exist)
	for (int32 a : Placed)
	{
		UObject* Actor = Hnx.Get(a)->Resolved;
		ApplySubobjects(Hnx, a);
		Hnx.ApplyTags(a, Actor);
	}
	for (int32 c : Created)
	{
		UActorComponent* C = Cast<UActorComponent>(Hnx.Get(c)->Resolved);
		if (C && C->GetOwner() && !C->IsRegistered())
		{
			C->RegisterComponent();
		}
	}

	// ---- volumes: their brushes from the cooked BSP (with the polygons the editor shows and edits)
	int32 Brushes = 0;
	for (int32 a : Placed)
	{
		ABrush* Brush = Cast<ABrush>(Hnx.Get(a)->Resolved);
		if (!Brush || Brush == World->GetDefaultBrush())
		{
			continue;
		}
		for (int32 c : Hnx.Children(a))
		{
			UModel* Model = Cast<UModel>(Hnx.Get(c)->Resolved);
			if (!Model)
			{
				continue;
			}
			int32 Remaining = 0;
			if (!Hnx.SerializeCooked(c, Model, Remaining) || Remaining != 0)
			{
				UE_LOG(LogHNMap, Error, TEXT("%s: the brush cannot be read (%d bytes left)"), *Brush->GetName(), Remaining);
				Errors++;
				continue;
			}
			if (BuildBrushPolys(Model) == 0)
			{
				UE_LOG(LogHNMap, Error, TEXT("%s: the brush has no polygons"), *Brush->GetName());
				Errors++;
			}
			Brushes++;
		}
	}

	// ---- landscape, foliage
	if (CookedLandscape)
	{
		if (LandscapeFile.IsEmpty())
		{
			UE_LOG(LogHNMap, Error, TEXT("The level has a landscape: -landscape=<file> is needed"));
			Errors++;
		}
		else
		{
			BuildLandscape(Hnx, World, CookedLandscape, LandscapeFile);
		}
	}
	if (CookedFoliage)
	{
		BuildFoliage(Hnx, World, CookedFoliage);
	}

	// ---- the level Blueprint, from the bytecode, and the values of the original level script actor
	if (CookedLevelScriptActor)
	{
		ULevelScriptBlueprint* LSB = Level->GetLevelScriptBlueprint(false);
		FHNBlueprintJob Job;
		Job.ClassIndex = Hnx.FindIndex(Hnx.Get(CookedLevelScriptActor)->ClassPath);
		Hnx.ClassRecord(Job.ClassIndex, Job.SuperIndex, Job.Properties);
		Job.PackageName = PackageName;
		Job.AssetName = WorldName;
		Job.Blueprint = LSB;
		// the original's name: a level Blueprint keeps the name it was made with (the world's name then), and its class is
		// <name>_C (Level_C in Intro_map and Level_1)
		const FString CookedClass = Hnx.Get(Job.ClassIndex) ? Hnx.Get(Job.ClassIndex)->Name : FString();
		if (CookedClass.EndsWith(TEXT("_C")) && LSB->GetName() != CookedClass.LeftChop(2))
		{
			if (StaticFindObjectFast(nullptr, LSB->GetOuter(), FName(*CookedClass.LeftChop(2))))
			{
				UE_LOG(LogHNMap, Error, TEXT("The level Blueprint cannot be named %s"), *CookedClass.LeftChop(2));
				Errors++;
			}
			else
			{
				LSB->Rename(*CookedClass.LeftChop(2), nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
			}
		}
		Hnx.SetResolved(Job.ClassIndex, LSB->GeneratedClass);
		RemoveAllNodes(LSB);
		// its variables
		TSet<FName> NoComponents;
		RebuildVariables(Hnx, Job, NoComponents);
		FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(LSB);
		BuildBlueprintSignatures(Hnx, Job);
		BuildBlueprintGraphs(Hnx, Job);
		CompileBlueprintChecked(LSB, true);
		// its class defaults: the variables' default values (Level_1's TV, the TV's media player). The references to the
		// level's actors (<actor>_ExecuteUbergraph_<class>_RefProperty) the compiler made and set.
		int32 CookedCDO = 0;
		TArray<FString> Defaults;
		if (CookedClass.Len() > 0 && LSB->GeneratedClass)
		{
			CookedCDO = Hnx.FindIndex(PackageName + TEXT(".Default__") + CookedClass);
			if (CookedCDO)
			{
				UObject* CDO = LSB->GeneratedClass->GetDefaultObject();
				Hnx.SetResolved(CookedCDO, CDO);
				Defaults = Hnx.TagNames(CookedCDO);
				Defaults.RemoveAll([](const FString& V) { return V == TEXT("UberGraphFrame") || (V.EndsWith(TEXT("_RefProperty")) && V.Contains(TEXT("_ExecuteUbergraph_"))); });
				Hnx.ApplyTags(CookedCDO, CDO, Defaults);
				UE_LOG(LogHNMap, Display, TEXT("Level Blueprint defaults: %d value(s)"), Defaults.Num());
			}
		}
		// then named after the world with its class kept, as the 4.12 editor does when it loads a map (ULevel::PostLoad)
		if (LSB->GetFName() != World->GetFName() && !StaticFindObjectFast(nullptr, LSB->GetOuter(), World->GetFName()))
		{
			LSB->Rename(*World->GetName(), LSB->GetOuter(), REN_DoNotDirty | REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional | REN_SkipGeneratedClasses);
		}
		// the graph names the generated classes of the Blueprints it uses (not their transient skeleton classes)
		TMap<UObject*, UObject*> ToGenerated;
		for (TObjectIterator<UClass> It; It; ++It)
		{
			UBlueprint* Owner = Cast<UBlueprint>(It->ClassGeneratedBy);
			if (Owner && Owner->GeneratedClass && *It != Owner->GeneratedClass)
			{
				ToGenerated.Add(*It, Owner->GeneratedClass);
			}
		}
		TArray<UEdGraph*> Graphs;
		LSB->GetAllGraphs(Graphs);
		for (UEdGraph* Graph : Graphs)
		{
			FArchiveReplaceObjectRef<UObject> Ar(Graph, ToGenerated, false, true, true);
		}
		if (ALevelScriptActor* LSA = Level->GetLevelScriptActor())
		{
			const FHnxObject& O = *Hnx.Get(CookedLevelScriptActor);
			if (LSA->GetFName() != FName(*O.Name) && !StaticFindObjectFast(nullptr, Level, FName(*O.Name)))
			{
				LSA->Rename(*O.Name, nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
			}
			Hnx.SetResolved(CookedLevelScriptActor, LSA);
			MapSubobjects(Hnx, CookedLevelScriptActor, LSA);
			// (the instance was made before the class had its defaults: it takes them, then its own values)
			if (CookedCDO && Defaults.Num() > 0)
			{
				Hnx.ApplyTags(CookedCDO, LSA, Defaults);
			}
			Hnx.ApplyTags(CookedLevelScriptActor, LSA);
		}
		else
		{
			UE_LOG(LogHNMap, Error, TEXT("The level Blueprint made no level script actor"));
			Errors++;
		}
	}

	// ---- navigation data (the cooked navmesh tiles)
	for (int32 a : Placed)
	{
		AActor* Actor = Cast<AActor>(Hnx.Get(a)->Resolved);
		if (Actor && Actor->IsA<ARecastNavMesh>())
		{
			int32 Remaining = 0;
			if (!Hnx.SerializeCooked(a, Actor, Remaining) || Remaining != 0)
			{
				UE_LOG(LogHNMap, Error, TEXT("%s: the navigation mesh cannot be read (%d bytes left)"), *Actor->GetName(), Remaining);
				Errors++;
			}
		}
	}

	// ---- the original's baked lighting on every component
	FBakedLightingStats Stats;
	for (int32 a : Placed)
	{
		ApplyBakedLighting(Hnx, a, Stats);
	}
	UE_LOG(LogHNMap, Display, TEXT("Baked lighting: %d static mesh components (%d lightmaps, %d shadowmaps), %d lights (%d static shadow depth maps)"),
		Stats.Meshes, Stats.MeshLightMaps, Stats.MeshShadowMaps, Stats.Lights, Stats.DepthMaps);
	Errors += Stats.Failed;
	int32 Captures = 0;
	for (int32 a : Placed)
	{
		Captures += RestoreReflectionCaptures(Hnx, a, Errors);
	}
	UE_LOG(LogHNMap, Display, TEXT("Reflection captures: %d with the original's captured data"), Captures);

	// ---- the level's own data through its serializer: the actor list in the original's order, the precomputed light
	// volume, precomputed visibility and volume distance field. The level keeps its own model, model components and
	// level script actor; the editor rebuilds texture streaming data.
	{
		UModel* OwnModel = Level->Model;
		TArray<UModelComponent*> OwnModelComponents = Level->ModelComponents;
		ALevelScriptActor* OwnLSA = Level->GetLevelScriptActor();
		TArray<AActor*> OwnActors = Level->Actors;
		// the original's textures that the rebuilt map makes itself (the landscape's height and weight maps) are only
		// named by the texture streaming data, which is rebuilt
		for (int32 i = 1; i <= Hnx.Objects.Num(); i++)
		{
			FHnxObject& O = *Hnx.Get(i);
			if (O.Kind == 1 && !O.Resolved && O.ClassPath == TEXT("/Script/Engine.Texture2D"))
			{
				Hnx.SetResolved(i, nullptr);
			}
		}
		// (the light volume must not be in the scene while it is loaded; the editor adds it again when the map is loaded)
		Level->ReleaseRenderingResources();
		int32 Remaining = 0;
		// the BSP: the original's model and model components (their elements, nodes and baked lighting)
		if (CookedModel)
		{
			for (UModelComponent* MC : OwnModelComponents)
			{
				if (MC && MC->IsRegistered())
				{
					MC->UnregisterComponent();
				}
			}
			FlushRenderingCommands();
			if (!Hnx.SerializeCooked(CookedModel, OwnModel, Remaining) || Remaining != 0)
			{
				UE_LOG(LogHNMap, Error, TEXT("The level's model cannot be read (%d bytes left)"), Remaining);
				Errors++;
			}
		}
		// (their values: cached static lighting, precomputed visibility id; the body setup the engine makes on load)
		TArray<FString> ModelComponentValues;
		ModelComponentValues.Add(TEXT("bHasCachedStaticLighting"));
		ModelComponentValues.Add(TEXT("VisibilityId"));
		for (const TPair<int32, UModelComponent*>& P : CookedModelComponents)
		{
			if (!Hnx.SerializeCooked(P.Key, P.Value, Remaining) || Remaining != 0)
			{
				UE_LOG(LogHNMap, Error, TEXT("%s cannot be read (%d bytes left)"), *P.Value->GetName(), Remaining);
				Errors++;
			}
			Hnx.ApplyTags(P.Key, P.Value, ModelComponentValues);
		}
		if (!Hnx.SerializeCooked(CookedLevel, Level, Remaining) || Remaining != 0)
		{
			UE_LOG(LogHNMap, Error, TEXT("The level's data cannot be read (%d bytes left)"), Remaining);
			Errors++;
		}
		Level->Model = OwnModel;
		if (CookedModelComponents.Num() == 0)
		{
			Level->ModelComponents = OwnModelComponents;
		}
		// the level's own values: the BSP as navigation geometry (navigation rebuilt at runtime takes the BSP from it:
		// without it the Neighbor lost the house's floors in Neighbor_3) and the lightmap/shadowmap totals
		TArray<FString> LevelValues;
		LevelValues.Add(TEXT("StaticNavigableGeometry"));
		LevelValues.Add(TEXT("ShadowmapTotalSize"));
		LevelValues.Add(TEXT("LightmapTotalSize"));
		// UE 4.13: the texture streaming build data are the level's texture guids plus each component's
		// StreamingTextureData (tagged, copied with the components)
		LevelValues.Add(TEXT("StreamingTextureGuids"));
		LevelValues.Add(TEXT("bTextureStreamingRotationChanged"));
		Hnx.ApplyTags(CookedLevel, Level, LevelValues);
		UE_LOG(LogHNMap, Display, TEXT("Static navigable geometry: %d vertices"), Level->StaticNavigableGeometry.Num());
		Level->ModelComponents.Remove(nullptr);
		UE_LOG(LogHNMap, Display, TEXT("BSP: %d nodes, %d surfaces, %d model components (%d with lightmaps)"), OwnModel->Nodes.Num(), OwnModel->Surfs.Num(),
			Level->ModelComponents.Num(), Level->ModelComponents.FilterByPredicate([](UModelComponent* MC) {
				for (const FModelElement& E : MC->GetElements()) { if (E.LightMap) return true; } return false; }).Num());
		Level->LevelScriptActor = OwnLSA;
		// the world settings first and the builder brush second, as the editor needs; the rest in the original's order,
		// then what the original does not have
		TArray<AActor*> Ordered;
		TSet<AActor*> Done;
		auto Add = [&](AActor* A) { if (A && !Done.Contains(A) && !A->IsPendingKill()) { Ordered.Add(A); Done.Add(A); } };
		Add(World->GetWorldSettings());
		Add(World->GetDefaultBrush());
		for (AActor* A : Level->Actors)
		{
			Add(A);
		}
		for (AActor* A : OwnActors)
		{
			Add(A);
		}
		(TArray<AActor*>&)Level->Actors = Ordered;
		UE_LOG(LogHNMap, Display, TEXT("Precomputed light volume: %s"), Level->PrecomputedLightVolume && Level->PrecomputedLightVolume->IsInitialized() ? TEXT("yes") : TEXT("no"));
	}

	UE_LOG(LogHNMap, Display, TEXT("%s: %d actors (%d spawned), %d subobjects added, %d components removed, %d brushes"), *PackageName,
		Placed.Num(), Spawned.Num(), Created.Num(), Destroyed, Brushes);
	for (const FString& M : Hnx.Missing)
	{
		UE_LOG(LogHNMap, Warning, TEXT("Unresolved: %s"), *M);
	}
	FAssetRegistryModule::AssetCreated(World);
	return SaveAsset(World) ? Placed.Num() : 0;
}
