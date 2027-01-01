#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "AssetRegistryModule.h"
#include "Animation/AnimSequence.h"
#include "Animation/Skeleton.h"
#include "Animation/BlendSpaceBase.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "StaticMeshResources.h"
#include "K2Node_FunctionEntry.h"
#include "Engine/LevelScriptBlueprint.h"
#include "Engine/LightMapTexture2D.h"
#include "Components/LightComponent.h"
#include "LandscapeComponent.h"
#include "PrecomputedLightVolume.h"
#include "LightMap.h"
#include "Components/ReflectionCaptureComponent.h"
#include "ShaderCompiler.h"
#include "TargetPlatform.h"
#include "Model.h"
#include "Components/ModelComponent.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNImport, Log, All);

namespace
{
	// Puts fatal errors (failed checks, out of memory) into the log with their message and call stack before the
	// engine's own handling, which in a commandlet can fail before it writes them
	class FHNErrorDevice : public FOutputDeviceError
	{
	public:
		FOutputDeviceError* Inner;

		explicit FHNErrorDevice(FOutputDeviceError* InInner) : Inner(InInner) {}

		virtual void Serialize(const TCHAR* Msg, ELogVerbosity::Type Verbosity, const class FName& Category) override
		{
			static ANSICHAR Stack[65536];
			Stack[0] = 0;
			FPlatformStackWalk::StackWalkAndDump(Stack, sizeof(Stack), 1);
			GLog->Logf(ELogVerbosity::Error, TEXT("HNImport fatal error: %s"), Msg);
			GLog->Logf(ELogVerbosity::Error, TEXT("%s"), ANSI_TO_TCHAR(Stack));
			GLog->Flush();
			Inner->Serialize(Msg, Verbosity, Category);
		}

		virtual void HandleError() override
		{
			Inner->HandleError();
		}
	};
}

UHNImportCommandlet::UHNImportCommandlet(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, Errors(0)
	, bCheckOnly(false)
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

int32 UHNImportCommandlet::Main(const FString& Params)
{
	FString Mode;
	FParse::Value(*Params, TEXT("mode="), Mode);

	static FHNErrorDevice ErrorDevice(GError);
	GError = &ErrorDevice;

	// The engine runs commandlets with GIsRequestingExit set (so that Ctrl+C exits at once), and FGCObject does not
	// register with the garbage collector while it is set: the editor's Blueprint reinstancers (and any other FGCObject
	// made here) would not keep their objects alive, and the first collection in the middle of a compile frees the
	// copies of the classes being reinstanced. Cleared for the run, as in the editor.
	TGuardValue<bool> NotExiting(GIsRequestingExit, false);

	// The asset registry is used while saving; have it complete before anything is loaded or saved.
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
	AssetRegistryModule.Get().SearchAllAssets(true);

	if (Mode == TEXT("resave") || Mode == TEXT("check"))
	{
		FString ListFile;
		FParse::Value(*Params, TEXT("list="), ListFile);
		TArray<FString> Lines;
		if (!FFileHelper::LoadANSITextFileToStrings(*ListFile, nullptr, Lines))
		{
			UE_LOG(LogHNImport, Error, TEXT("Cannot read %s"), *ListFile);
			return 1;
		}
		TArray<FString> Names;
		for (const FString& Line : Lines)
		{
			FString Name = Line;
			Name.Trim();
			Name.TrimTrailing();
			if (!Name.IsEmpty())
			{
				Names.Add(Name);
			}
		}
		bCheckOnly = Mode == TEXT("check");
		Resave(Names);
	}
	else if (Mode == TEXT("dumprefl"))
	{
		FString OutFile;
		FParse::Value(*Params, TEXT("out="), OutFile);
		DumpReflection(OutFile);
	}
	else if (Mode == TEXT("dumpapi"))
	{
		FString OutFile;
		FParse::Value(*Params, TEXT("out="), OutFile);
		DumpApi(OutFile);
	}
	else if (Mode == TEXT("shaders"))
	{
		// the materials of -list compiled as the cooker compiles them for -platform (default WindowsNoEditor) and
		// serialized as it saves them; each material's shader bytecode (DXBC: checksum, size) goes to -out, to compare
		// with the game's cooked materials (ue4dec shader-sums)
		// (-dumpdir=: each material's serialized data to <dir>/<package path with _>.bin, for ue4dec dxbc-dump)
		FString ListFile, OutFile, DumpDir, PlatformName = TEXT("WindowsNoEditor");
		FParse::Value(*Params, TEXT("list="), ListFile);
		FParse::Value(*Params, TEXT("out="), OutFile);
		FParse::Value(*Params, TEXT("dumpdir="), DumpDir);
		FParse::Value(*Params, TEXT("platform="), PlatformName);
		TArray<FString> Lines;
		FFileHelper::LoadANSITextFileToStrings(*ListFile, nullptr, Lines);
		ITargetPlatform* Target = GetTargetPlatformManagerRef().FindTargetPlatform(PlatformName);
		if (!Target)
		{
			UE_LOG(LogHNImport, Error, TEXT("No target platform %s"), *PlatformName);
			return 1;
		}
		TArray<UMaterialInterface*> Materials;
		for (const FString& Line : Lines)
		{
			FString Name = Line;
			Name.Trim();
			Name.TrimTrailing();
			if (Name.IsEmpty())
			{
				continue;
			}
			UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, *(Name + TEXT(".") + FPackageName::GetLongPackageAssetName(Name)));
			if (!M)
			{
				UE_LOG(LogHNImport, Error, TEXT("Could not load %s"), *Name);
				Errors++;
				continue;
			}
			M->AddToRoot();
			M->BeginCacheForCookedPlatformData(Target);
			Materials.Add(M);
		}
		// the shader compiles
		for (;;)
		{
			bool bDone = true;
			for (UMaterialInterface* M : Materials)
			{
				bDone &= M->IsCachedCookedPlatformDataLoaded(Target);
			}
			if (bDone)
			{
				break;
			}
			GShaderCompilingManager->ProcessAsyncResults(true, false);
			FPlatformProcess::Sleep(0.05f);
		}
		// (a memory writer that takes object references: only the shader bytecode is looked at)
		class FCookWriter : public FMemoryWriter
		{
		public:
			FCookWriter(TArray<uint8>& InBytes) : FMemoryWriter(InBytes, true) {}
			virtual FArchive& operator<<(UObject*& Res) override { int32 None = 0; *this << None; return *this; }
			virtual FArchive& operator<<(FLazyObjectPtr& Value) override { int32 None = 0; *this << None; return *this; }
			virtual FArchive& operator<<(FAssetPtr& Value) override { FString Path; *this << Path; return *this; }
			virtual FArchive& operator<<(FStringAssetReference& Value) override { FString Path = Value.ToString(); *this << Path; return *this; }
		};
		FString Out;
		for (UMaterialInterface* M : Materials)
		{
			TArray<uint8> Bytes;
			FCookWriter Writer(Bytes);
			Writer.SetCookingTarget(Target);
			M->Serialize(Writer);
			if (!DumpDir.IsEmpty())
			{
				FFileHelper::SaveArrayToFile(Bytes, *(DumpDir / M->GetOutermost()->GetName().Mid(1).Replace(TEXT("/"), TEXT("_")) + TEXT(".bin")));
			}
			FString Sums;
			int32 Count = 0;
			for (int32 i = 0; i + 32 <= Bytes.Num(); i++)
			{
				if (Bytes[i] == 'D' && Bytes[i + 1] == 'X' && Bytes[i + 2] == 'B' && Bytes[i + 3] == 'C')
				{
					const int32 Size = *(const int32*)(Bytes.GetData() + i + 24);
					FString Sum;
					for (int32 k = 0; k < 16; k++)
					{
						Sum += FString::Printf(TEXT("%02X"), Bytes[i + 4 + k]);
					}
					Sums += FString::Printf(TEXT("\t%s:%d"), *Sum, Size);
					Count++;
					i += FMath::Max(Size, 4) - 1;
				}
			}
			Out += FString::Printf(TEXT("%s\t%d%s\n"), *M->GetOutermost()->GetName(), Count, *Sums);
			M->ClearAllCachedCookedPlatformData();
			M->RemoveFromRoot();
		}
		FFileHelper::SaveStringToFile(Out, *OutFile);
		UE_LOG(LogHNImport, Display, TEXT("Shaders of %d materials written to %s"), Materials.Num(), *OutFile);
	}
	else if (Mode == TEXT("dumpmacros"))
	{
		// the engine's standard macros as graphs (nodes, pins, links), for folding expanded macros back into macro nodes
		FString OutFile;
		FParse::Value(*Params, TEXT("out="), OutFile);
		UBlueprint* Macros = LoadObject<UBlueprint>(nullptr, TEXT("/Engine/EditorBlueprintResources/StandardMacros.StandardMacros"));
		FString Out;
		for (UEdGraph* G : Macros ? Macros->MacroGraphs : TArray<UEdGraph*>())
		{
			Out += FString::Printf(TEXT("MACRO\t%s\n"), *G->GetName());
			for (UEdGraphNode* N : G->Nodes)
			{
				Out += FString::Printf(TEXT("  NODE\t%s\t%s\t%s\n"), *N->GetName(), *N->GetClass()->GetName(), *N->GetNodeTitle(ENodeTitleType::FullTitle).ToString().Replace(TEXT("\n"), TEXT(" | ")));
				for (UEdGraphPin* P : N->Pins)
				{
					FString Links;
					for (UEdGraphPin* L : P->LinkedTo)
					{
						Links += FString::Printf(TEXT(" -> %s.%s"), *L->GetOwningNode()->GetName(), *L->PinName);
					}
					Out += FString::Printf(TEXT("    PIN\t%s\t%s\t%s\t%s%s\n"), P->Direction == EGPD_Input ? TEXT("in") : TEXT("out"), *P->PinName,
						*P->PinType.PinCategory, *P->DefaultValue, *Links);
				}
			}
		}
		FFileHelper::SaveStringToFile(Out, *OutFile);
	}
	else if (Mode == TEXT("cues") || Mode == TEXT("blueprints") || Mode == TEXT("structs") || Mode == TEXT("enums"))
	{
		FString HnxName;
		FParse::Value(*Params, TEXT("hnx="), HnxName);
		FParse::Value(*Params, TEXT("graphs="), GraphsFile);
		FHnxFile Hnx;
		if (!Hnx.Load(HnxName))
		{
			return 1;
		}
		if (Mode == TEXT("cues"))
		{
			UE_LOG(LogHNImport, Display, TEXT("Built %d sound cues"), BuildSoundCues(Hnx));
		}
		else if (Mode == TEXT("structs"))
		{
			UE_LOG(LogHNImport, Display, TEXT("Built %d structs"), BuildUserStructs(Hnx));
		}
		else if (Mode == TEXT("enums"))
		{
			UE_LOG(LogHNImport, Display, TEXT("Fixed %d enums"), FixUserEnums(Hnx));
		}
		else
		{
			UE_LOG(LogHNImport, Display, TEXT("Built %d Blueprints"), BuildBlueprints(Hnx));
		}
		for (const FString& M : Hnx.Missing)
		{
			UE_LOG(LogHNImport, Warning, TEXT("Unresolved: %s"), *M);
		}
	}
	else if (Mode == TEXT("map"))
	{
		FString HnxName, TexturesFile, LandscapeFile;
		FParse::Value(*Params, TEXT("hnx="), HnxName);
		FParse::Value(*Params, TEXT("textures="), TexturesFile);
		FParse::Value(*Params, TEXT("landscape="), LandscapeFile);
		FParse::Value(*Params, TEXT("graphs="), GraphsFile);
		FHnxFile Hnx;
		if (!Hnx.Load(HnxName))
		{
			return 1;
		}
		UE_LOG(LogHNImport, Display, TEXT("Map built with %d actors"), BuildMap(Hnx, TexturesFile, LandscapeFile));
	}
	else if (Mode == TEXT("bspinfo"))
	{
		// the BSP of a map (-map=): the model's sizes, the surfaces' materials and texture vectors, the model components'
		// elements (materials, lightmaps)
		FString MapName;
		FParse::Value(*Params, TEXT("map="), MapName);
		UPackage* Package = LoadPackage(nullptr, *MapName, LOAD_None);
		UWorld* World = Package ? UWorld::FindWorldInPackage(Package) : nullptr;
		if (!World)
		{
			UE_LOG(LogHNImport, Error, TEXT("Cannot load %s"), *MapName);
			return 1;
		}
		UModel* M = World->PersistentLevel->Model;
		UE_LOG(LogHNImport, Display, TEXT("Model %s: %d nodes, %d surfaces, %d verts, %d points, %d vectors, %d render vertices"), *M->GetPathName(),
			M->Nodes.Num(), M->Surfs.Num(), M->Verts.Num(), M->Points.Num(), M->Vectors.Num(), M->VertexBuffer.Vertices.Num());
		TMap<FString, int32> SurfMaterials;
		int32 NoMaterial = 0, BadVectors = 0, ZeroVectors = 0;
		for (const FBspSurf& S : M->Surfs)
		{
			if (S.Material)
			{
				SurfMaterials.FindOrAdd(S.Material->GetPathName())++;
			}
			else
			{
				NoMaterial++;
			}
			if (!M->Vectors.IsValidIndex(S.vTextureU) || !M->Vectors.IsValidIndex(S.vTextureV) || !M->Points.IsValidIndex(S.pBase))
			{
				BadVectors++;
			}
			else if (M->Vectors[S.vTextureU].IsNearlyZero() || M->Vectors[S.vTextureV].IsNearlyZero())
			{
				ZeroVectors++;
			}
		}
		UE_LOG(LogHNImport, Display, TEXT("Surfaces without material: %d; texture vectors out of range: %d, zero: %d"), NoMaterial, BadVectors, ZeroVectors);
		for (const TPair<FString, int32>& P : SurfMaterials)
		{
			UE_LOG(LogHNImport, Display, TEXT("  surface material %s x%d"), *P.Key, P.Value);
		}
		for (UModelComponent* MC : World->PersistentLevel->ModelComponents)
		{
			if (!MC)
			{
				UE_LOG(LogHNImport, Display, TEXT("  (null model component)"));
				continue;
			}
			for (const FModelElement& E : MC->GetElements())
			{
				UE_LOG(LogHNImport, Display, TEXT("  %s element: %s, %d nodes, lightmap %d, shadowmap %d"), *MC->GetName(),
					E.Material ? *E.Material->GetPathName() : TEXT("NO MATERIAL"), E.Nodes.Num(), E.LightMap ? 1 : 0, E.ShadowMap ? 1 : 0);
			}
		}
		if (M->Surfs.Num() > 0)
		{
			const FBspSurf& S = M->Surfs[0];
			UE_LOG(LogHNImport, Display, TEXT("Surface 0: base %s, U %s, V %s, normal %s, flags 0x%x, lightmap scale %f"),
				M->Points.IsValidIndex(S.pBase) ? *M->Points[S.pBase].ToString() : TEXT("-"),
				M->Vectors.IsValidIndex(S.vTextureU) ? *M->Vectors[S.vTextureU].ToString() : TEXT("-"),
				M->Vectors.IsValidIndex(S.vTextureV) ? *M->Vectors[S.vTextureV].ToString() : TEXT("-"),
				M->Vectors.IsValidIndex(S.vNormal) ? *M->Vectors[S.vNormal].ToString() : TEXT("-"), S.PolyFlags, S.LightMapScale);
		}
	}
	else if (Mode == TEXT("gc"))
	{
		// loads every package of -list, collecting garbage every -every packages and at the end (a class the collector
		// cannot walk fails its checks here, as it would in the editor)
		FString ListFile;
		int32 Every = 100;
		FParse::Value(*Params, TEXT("list="), ListFile);
		FParse::Value(*Params, TEXT("every="), Every);
		TArray<FString> Lines;
		FFileHelper::LoadANSITextFileToStrings(*ListFile, nullptr, Lines);
		int32 Loaded = 0, Collections = 0;
		for (const FString& Line : Lines)
		{
			FString Name = Line;
			Name.Trim();
			Name.TrimTrailing();
			if (Name.IsEmpty())
			{
				continue;
			}
			UE_LOG(LogHNImport, Display, TEXT("Loading %s"), *Name);
			if (!LoadPackage(nullptr, *Name, LOAD_None))
			{
				UE_LOG(LogHNImport, Error, TEXT("Could not load %s"), *Name);
				Errors++;
			}
			if (++Loaded % FMath::Max(Every, 1) == 0)
			{
				CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS, true);
				Collections++;
			}
		}
		CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS, true);
		UE_LOG(LogHNImport, Display, TEXT("Loaded %d packages, %d collections"), Loaded, Collections + 1);
	}
	else if (Mode == TEXT("matpatch"))
	{
		// (-only=<package>,...: just those materials of the patch file)
		FString PatchFile, OnlyList;
		FParse::Value(*Params, TEXT("patch="), PatchFile);
		FParse::Value(*Params, TEXT("only="), OnlyList, false);
		TArray<FString> Only;
		OnlyList.ParseIntoArray(Only, TEXT(","), true);
		PatchMaterials(PatchFile, Only);
	}
	else if (Mode == TEXT("play"))
	{
		FString MapName, PreviewList;
		int32 Frames = 150, Sessions = 2;
		FParse::Value(*Params, TEXT("map="), MapName);
		FParse::Value(*Params, TEXT("frames="), Frames);
		FParse::Value(*Params, TEXT("sessions="), Sessions);
		FParse::Value(*Params, TEXT("previews="), PreviewList, false);
		TArray<FString> Previews;
		PreviewList.ParseIntoArray(Previews, TEXT(","), true);
		UE_LOG(LogHNImport, Display, TEXT("Played %d session(s)"), PlayMap(MapName, Frames, Sessions, Previews));
	}
	else
	{
		UE_LOG(LogHNImport, Error, TEXT("Unknown mode '%s'"), *Mode);
		return 1;
	}

	UE_LOG(LogHNImport, Display, TEXT("HNImport %s finished with %d error(s)"), *Mode, Errors);
	return Errors == 0 ? 0 : 1;
}

// Reflection of the rebuilt game module in the format of ue4dec's reflection_exact.tsv, with member offsets relative to the
// end of the parent class (engine classes are bigger in the editor than in the shipped game, so absolute offsets differ)
static void AppendProperty(FString& Out, UProperty* P, int32 Base, const TCHAR* Indent)
{
	FString Ref;
	if (UObjectPropertyBase* OP = Cast<UObjectPropertyBase>(P)) Ref = OP->PropertyClass ? OP->PropertyClass->GetName() : TEXT("");
	if (UClassProperty* CP = Cast<UClassProperty>(P)) Ref = CP->MetaClass ? CP->MetaClass->GetName() : TEXT("");
	if (UStructProperty* SP = Cast<UStructProperty>(P)) Ref = SP->Struct->GetName();
	if (UByteProperty* BP = Cast<UByteProperty>(P)) Ref = BP->Enum ? BP->Enum->GetName() : TEXT("");
	// delegates: their signature, Owner::Name__DelegateSignature as reflection_exact.tsv writes it
	UFunction* Sig = Cast<UMulticastDelegateProperty>(P) ? Cast<UMulticastDelegateProperty>(P)->SignatureFunction : Cast<UDelegateProperty>(P) ? Cast<UDelegateProperty>(P)->SignatureFunction : nullptr;
	if (Sig) Ref = Sig->GetOuter()->GetName() + TEXT("::") + Sig->GetName();
	uint32 Mask = 0;
	if (UBoolProperty* B = Cast<UBoolProperty>(P))
	{
		if (B->IsNativeBool())
		{
			Mask = 0xFF;
		}
		else
		{
			// set it in a zeroed buffer and see which bit changed (the masks are private in 4.10)
			uint8 Buffer[16] = { 0 };
			B->SetPropertyValue(Buffer, true);
			for (int32 i = 0; i < 16 && !Mask; i++) Mask = Buffer[i];
		}
	}
	Out += FString::Printf(TEXT("%s%s\t%s\trel=0x%X\tflags=0x%llX\tsize=%d\tref=%s\tmask=0x%X\n"), Indent, *P->GetClass()->GetName(), *P->GetName(),
		P->GetOffset_ForDebug() - Base, (uint64)P->PropertyFlags, P->ElementSize, *Ref, Mask);
	if (UArrayProperty* AP = Cast<UArrayProperty>(P)) AppendProperty(Out, AP->Inner, 0, TEXT("    "));
}

void UHNImportCommandlet::DumpReflection(const FString& OutFile)
{
	UPackage* Pkg = FindObject<UPackage>(nullptr, TEXT("/Script/HelloNeighborReborn"));
	FString Out;
	for (TObjectIterator<UStruct> It; It; ++It)
	{
		UStruct* S = *It;
		if (S->GetOutermost() != Pkg || S->IsA<UFunction>()) continue;
		UClass* C = Cast<UClass>(S);
		int32 Base = S->GetSuperStruct() ? S->GetSuperStruct()->GetPropertiesSize() : 0;
		if (C)
			Out += FString::Printf(TEXT("CLASS\t%s\tsuper=%s\tsize=0x%X\trelsize=0x%X\tflags=0x%08X\tconfig=%s\n"), *C->GetName(), *C->GetSuperClass()->GetName(),
				C->GetPropertiesSize(), C->GetPropertiesSize() - Base, (uint32)C->ClassFlags, *C->ClassConfigName.ToString());
		else
			Out += FString::Printf(TEXT("STRUCT\t%s\tsize=0x%X\tflags=0x%X\n"), *S->GetName(), S->GetPropertiesSize(), Cast<UScriptStruct>(S) ? (uint32)Cast<UScriptStruct>(S)->StructFlags : 0);
		for (TFieldIterator<UProperty> P(S, EFieldIteratorFlags::ExcludeSuper); P; ++P) AppendProperty(Out, *P, C ? Base : 0, TEXT("  "));
		if (C)
			for (TFieldIterator<UFunction> F(C, EFieldIteratorFlags::ExcludeSuper); F; ++F)
			{
				Out += FString::Printf(TEXT("FUNCTION\t%s::%s\tflags=0x%08X\tparms=0x%X\n"), *C->GetName(), *F->GetName(), (uint32)F->FunctionFlags, F->ParmsSize);
				for (TFieldIterator<UProperty> P(*F); P; ++P) AppendProperty(Out, *P, 0, TEXT("  "));
			}
	}
	for (TObjectIterator<UEnum> It; It; ++It)
	{
		if (It->GetOutermost() != Pkg) continue;
		FString Names;
		for (int32 i = 0; i < It->NumEnums(); i++) Names += (i ? TEXT(",") : TEXT("")) + It->GetEnum(i).ToString() + FString::Printf(TEXT("=%d"), It->GetValueByIndex(i));
		Out += FString::Printf(TEXT("ENUM\t%s\tcppform=%d\tvalues=%s\n"), *It->GetName(), (int32)It->GetCppForm(), *Names);
	}
	FFileHelper::SaveStringToFile(Out, *OutFile);
	UE_LOG(LogHNImport, Display, TEXT("Reflection written to %s"), *OutFile);
}

bool UHNImportCommandlet::SaveAsset(UObject* Asset)
{
	UPackage* Package = Asset->GetOutermost();
	const FString File = FPackageName::LongPackageNameToFilename(Package->GetName(),
		Asset->IsA<UWorld>() ? FPackageName::GetMapPackageExtension() : FPackageName::GetAssetPackageExtension());
	Package->SetDirtyFlag(true);
	if (!UPackage::SavePackage(Package, Asset, RF_Standalone, *File, GError, nullptr, false, true, SAVE_NoError))
	{
		UE_LOG(LogHNImport, Error, TEXT("Failed to save %s"), *File);
		Errors++;
		return false;
	}
	return true;
}

int32 UHNImportCommandlet::Resave(const TArray<FString>& PackageNames)
{
	TArray<UObject*> Assets;
	for (const FString& Name : PackageNames)
	{
		UPackage* Package = LoadPackage(nullptr, *Name, LOAD_None);
		UObject* Asset = Package ? FindObject<UObject>(Package, *FPackageName::GetLongPackageAssetName(Name)) : nullptr;
		if (!Asset)
		{
			UE_LOG(LogHNImport, Error, TEXT("Could not load %s"), *Name);
			Errors++;
			continue;
		}
		Assets.Add(Asset);
	}

	for (UObject* Asset : Assets)
	{
		FString Info;
		if (USkeletalMesh* Mesh = Cast<USkeletalMesh>(Asset))
		{
			FSkeletalMeshResource* Resource = Mesh->GetImportedResource();
			const FStaticLODModel& LOD = Resource->LODModels[0];
			// UE 4.13: the chunks are merged into the sections, every vertex is a soft vertex
			int32 Soft = 0, Rigid = 0;
			for (const FSkelMeshSection& Section : LOD.Sections)
			{
				Soft += Section.SoftVertices.Num();
			}
			Info = FString::Printf(TEXT("%d bones, %d LODs, LOD0: %d vertices (%d rigid + %d soft), %d sections, %d indices, skeleton %s, physics %s"),
				Mesh->RefSkeleton.GetNum(), Resource->LODModels.Num(), LOD.NumVertices, Rigid, Soft, LOD.Sections.Num(),
				LOD.MultiSizeIndexContainer.GetIndexBuffer()->Num(),
				Mesh->Skeleton ? *Mesh->Skeleton->GetName() : TEXT("none"), Mesh->PhysicsAsset ? *Mesh->PhysicsAsset->GetName() : TEXT("none"));
			if (Rigid + Soft != (int32)LOD.NumVertices)
			{
				UE_LOG(LogHNImport, Error, TEXT("%s: section vertices do not add up"), *Asset->GetPathName());
				Errors++;
			}
		}
		else if (UAnimSequence* Seq = Cast<UAnimSequence>(Asset))
		{
			Info = FString::Printf(TEXT("%d frames, %.4f s, %d raw tracks, %d track names, %d compressed bytes, skeleton %s"),
				Seq->NumFrames, Seq->SequenceLength, Seq->RawAnimationData.Num(), Seq->AnimationTrackNames.Num(),
				Seq->CompressedByteStream.Num(), Seq->GetSkeleton() ? *Seq->GetSkeleton()->GetName() : TEXT("none"));
			if (Seq->RawAnimationData.Num() != Seq->TrackToSkeletonMapTable.Num() || Seq->AnimationTrackNames.Num() != Seq->TrackToSkeletonMapTable.Num())
			{
				UE_LOG(LogHNImport, Error, TEXT("%s: raw data / track tables do not match"), *Asset->GetPathName());
				Errors++;
			}
			for (const FRawAnimSequenceTrack& Track : Seq->RawAnimationData)
			{
				if ((Track.PosKeys.Num() != 1 && Track.PosKeys.Num() != Seq->NumFrames) || (Track.RotKeys.Num() != 1 && Track.RotKeys.Num() != Seq->NumFrames))
				{
					UE_LOG(LogHNImport, Error, TEXT("%s: raw track key counts are wrong"), *Asset->GetPathName());
					Errors++;
					break;
				}
			}
		}
		else if (USkeleton* Skeleton = Cast<USkeleton>(Asset))
		{
			Info = FString::Printf(TEXT("%d bones, %d bone tree nodes, guid %s"), Skeleton->GetReferenceSkeleton().GetNum(),
				Skeleton->GetBoneTree().Num(), *Skeleton->GetGuid().ToString());
			for (int32 b = 0; b < Skeleton->GetReferenceSkeleton().GetNum() && b < 80; b++)
			{
				Info += (b ? TEXT(", ") : TEXT(": ")) + Skeleton->GetReferenceSkeleton().GetBoneName(b).ToString();
			}
		}
		else if (UPhysicsAsset* Physics = Cast<UPhysicsAsset>(Asset))
		{
			Info = FString::Printf(TEXT("%d bodies, %d constraints"), Physics->SkeletalBodySetups.Num(), Physics->ConstraintSetup.Num());
		}
		else if (UBlendSpaceBase* BlendSpace = Cast<UBlendSpaceBase>(Asset))
		{
			Info = FString::Printf(TEXT("%d samples, skeleton %s"), BlendSpace->GetBlendSamples().Num(),
				BlendSpace->GetSkeleton() ? *BlendSpace->GetSkeleton()->GetName() : TEXT("none"));
		}
		else if (UStaticMesh* StaticMesh = Cast<UStaticMesh>(Asset))
		{
			const FStaticMeshLODResources* LOD = StaticMesh->RenderData && StaticMesh->RenderData->LODResources.Num() > 0 ? &StaticMesh->RenderData->LODResources[0] : nullptr;
			Info = FString::Printf(TEXT("%d source models, %d LODs, LOD0: %d vertices, %d sections, lightmap res %d, body %s"),
				StaticMesh->SourceModels.Num(), StaticMesh->RenderData ? StaticMesh->RenderData->LODResources.Num() : 0,
				LOD ? LOD->GetNumVertices() : 0, LOD ? LOD->Sections.Num() : 0, StaticMesh->LightMapResolution,
				StaticMesh->BodySetup ? TEXT("yes") : TEXT("no"));
			// what static lighting depends on: the lightmap UV channel and how the render data was built
			if (StaticMesh->SourceModels.Num() > 0 && LOD)
			{
				const FMeshBuildSettings& B = StaticMesh->SourceModels[0].BuildSettings;
				uint32 UVHash = 0;
				const int32 Channel = StaticMesh->LightMapCoordinateIndex;
				if (Channel < (int32)LOD->VertexBuffer.GetNumTexCoords())
				{
					for (uint32 v = 0; v < LOD->VertexBuffer.GetNumVertices(); v++)
					{
						const FVector2D UV = LOD->VertexBuffer.GetVertexUV(v, Channel);
						UVHash = FCrc::MemCrc32(&UV, sizeof(UV), UVHash);
					}
				}
				Info += FString::Printf(TEXT(", lightmap UV channel %d of %d (crc %08X), generate lightmap UVs %d (%d->%d), recompute normals %d tangents %d, full precision UVs %d"),
					Channel, LOD->VertexBuffer.GetNumTexCoords(), UVHash, B.bGenerateLightmapUVs, B.SrcLightmapIndex, B.DstLightmapIndex,
					B.bRecomputeNormals, B.bRecomputeTangents, B.bUseFullPrecisionUVs);
			}
		}
		else if (UTexture2D* Texture = Cast<UTexture2D>(Asset))
		{
			Info = FString::Printf(TEXT("%dx%d, %d mips, format %s, source %s"), Texture->GetSizeX(), Texture->GetSizeY(), Texture->GetNumMips(),
				GetPixelFormatString(Texture->GetPixelFormat()), Texture->Source.IsValid() ? TEXT("yes") : TEXT("no"));
		}
		else if (UMaterialInterface* Material = Cast<UMaterialInterface>(Asset))
		{
			UMaterial* Base = Material->GetMaterial();
			Info = FString::Printf(TEXT("base %s"), Base ? *Base->GetPathName() : TEXT("none"));
		}
		else if (UWorld* World = Cast<UWorld>(Asset))
		{
			// what the saved map carries: actors, baked lighting, the level Blueprint
			ULevel* Level = World->PersistentLevel;
			int32 Actors = 0, Meshes = 0, MeshLightMaps = 0, MeshShadowMaps = 0, Landscape = 0, LandscapeLightMaps = 0, Lights = 0, LightTextures = 0, Captures = 0, CapturesWithData = 0;
			int32 LODLightMaps = 0, LODShadowMaps = 0, LandscapeShadowMaps = 0, DepthMaps = 0;
			for (AActor* A : Level->Actors)
			{
				Actors += A ? 1 : 0;
			}
			TArray<UObject*> Objects;
			GetObjectsWithOuter(World->GetOutermost(), Objects, true);
			int32 Listed = 0;
			for (UObject* O : Objects)
			{
				// how the baked lighting textures are sampled (first few)
				if (UTexture2D* T = Cast<UTexture2D>(O))
				{
					if ((O->IsA<ULightMapTexture2D>() || O->GetClass()->GetName() == TEXT("ShadowMapTexture2D")) && Listed++ < 4)
					{
						UE_LOG(LogHNImport, Display, TEXT("  %s %s: %dx%d, %d mips, format %s, SRGB %d, compression settings %d, no compression %d, mip gen %d, LOD group %d, filter %d, flags 0x%X, source %dx%d %d mips"),
							*O->GetClass()->GetName(), *O->GetName(), T->GetSizeX(), T->GetSizeY(), T->GetNumMips(), GetPixelFormatString(T->GetPixelFormat()),
							T->SRGB, (int32)T->CompressionSettings, T->CompressionNone, (int32)T->MipGenSettings, (int32)T->LODGroup, (int32)T->Filter,
							O->IsA<ULightMapTexture2D>() ? (uint32)Cast<ULightMapTexture2D>(O)->LightmapFlags : 0,
							T->Source.GetSizeX(), T->Source.GetSizeY(), T->Source.GetNumMips());
					}
				}
				if (UStaticMeshComponent* M = Cast<UStaticMeshComponent>(O))
				{
					if (M->IsTemplate())
					{
						continue;
					}
					Meshes++;
					bool bLightMap = false, bShadowMap = false;
					for (const FStaticMeshComponentLODInfo& LOD : M->LODData)
					{
						bLightMap |= LOD.LightMap != nullptr;
						bShadowMap |= LOD.ShadowMap != nullptr;
						LODLightMaps += LOD.LightMap != nullptr ? 1 : 0;
						LODShadowMaps += LOD.ShadowMap != nullptr ? 1 : 0;
					}
					MeshLightMaps += bLightMap ? 1 : 0;
					MeshShadowMaps += bShadowMap ? 1 : 0;
				}
				else if (ULandscapeComponent* L = Cast<ULandscapeComponent>(O))
				{
					Landscape++;
					LandscapeLightMaps += L->LightMap ? 1 : 0;
					LandscapeShadowMaps += L->ShadowMap ? 1 : 0;
				}
				else if (ULightComponent* LC = Cast<ULightComponent>(O))
				{
					Lights += LC->IsTemplate() ? 0 : 1;
					DepthMaps += !LC->IsTemplate() && LC->StaticShadowDepthMap.Data.ShadowMapSizeX > 0 ? 1 : 0;
				}
				else if (O->IsA<ULightMapTexture2D>())
				{
					LightTextures++;
				}
				else if (UReflectionCaptureComponent* C = Cast<UReflectionCaptureComponent>(O))
				{
					Captures += C->IsTemplate() ? 0 : 1;
					CapturesWithData += !C->IsTemplate() && C->GetFullHDRData() ? 1 : 0;
				}
			}
			// each light that has static lighting: how many lightmaps (and irrelevant-light lists) name its GUID
			TArray<FLightMap*> LightMaps;
			TArray<const TArray<FGuid>*> Irrelevant;
			for (UObject* O : Objects)
			{
				if (UStaticMeshComponent* M = Cast<UStaticMeshComponent>(O))
				{
					for (const FStaticMeshComponentLODInfo& LOD : M->LODData)
					{
						if (LOD.LightMap)
						{
							LightMaps.Add(LOD.LightMap);
						}
					}
					Irrelevant.Add(&M->IrrelevantLights);
				}
				else if (ULandscapeComponent* L = Cast<ULandscapeComponent>(O))
				{
					if (L->LightMap)
					{
						LightMaps.Add(L->LightMap);
					}
					Irrelevant.Add(&L->IrrelevantLights);
				}
			}
			int32 LightsUncovered = 0;
			for (UObject* O : Objects)
			{
				ULightComponent* Light = Cast<ULightComponent>(O);
				if (!Light || Light->IsTemplate() || Light->Mobility == EComponentMobility::Movable)
				{
					continue;
				}
				int32 InLightMaps = 0, InIrrelevant = 0;
				for (FLightMap* LM : LightMaps)
				{
					InLightMaps += LM->ContainsLight(Light->LightGuid) ? 1 : 0;
				}
				for (const TArray<FGuid>* I : Irrelevant)
				{
					InIrrelevant += I->Contains(Light->LightGuid) ? 1 : 0;
				}
				LightsUncovered += InLightMaps == 0 ? 1 : 0;
				UE_LOG(LogHNImport, Display, TEXT("  light %s: mobility %d, guid %s, valid %d, in %d lightmaps, irrelevant to %d"), *Light->GetPathName(),
					(int32)Light->Mobility, *Light->LightGuid.ToString(), Light->bPrecomputedLightingIsValid, InLightMaps, InIrrelevant);
			}
			ULevelScriptBlueprint* LSB = Level->GetLevelScriptBlueprint(true);
			Info = FString::Printf(TEXT("%d actors; %d static mesh components (%d with lightmaps, %d with shadowmaps; %d LOD lightmaps, %d LOD shadowmaps), %d landscape components (%d lightmaps, %d shadowmaps), %d lights (%d static shadow depth maps), %d lightmap textures, %d reflection captures (%d with captured data), precomputed light volume %s; level Blueprint %s, class %s (status %d)"),
				Actors, Meshes, MeshLightMaps, MeshShadowMaps, LODLightMaps, LODShadowMaps, Landscape, LandscapeLightMaps, LandscapeShadowMaps, Lights, DepthMaps, LightTextures, Captures, CapturesWithData,
				Level->PrecomputedLightVolume && Level->PrecomputedLightVolume->IsInitialized() ? TEXT("loaded") : TEXT("empty"),
				LSB ? *LSB->GetName() : TEXT("none"), LSB && LSB->GeneratedClass ? *LSB->GeneratedClass->GetName() : TEXT("none"), LSB ? (int32)LSB->Status : -1);
		}
		else if (UBlueprint* BP = Cast<UBlueprint>(Asset))
		{
			// graphs: functions with where their signature comes from, interfaces with their graphs
			Info = FString::Printf(TEXT("status %d, parent %s"), (int32)BP->Status, BP->ParentClass ? *BP->ParentClass->GetName() : TEXT("none"));
			for (UEdGraph* G : BP->FunctionGraphs)
			{
				FString Sig;
				for (UEdGraphNode* N : G->Nodes)
				{
					if (UK2Node_FunctionEntry* E = Cast<UK2Node_FunctionEntry>(N))
					{
						Sig = FString::Printf(TEXT("%s:%s, %d user pins"), E->SignatureClass ? *E->SignatureClass->GetName() : TEXT("-"),
							*E->SignatureName.ToString(), E->UserDefinedPins.Num());
					}
				}
				Info += FString::Printf(TEXT("\n    function %s (%s)"), *G->GetName(), *Sig);
			}
			for (const FBPInterfaceDescription& D : BP->ImplementedInterfaces)
			{
				Info += FString::Printf(TEXT("\n    interface %s:"), D.Interface ? *D.Interface->GetName() : TEXT("none"));
				for (UEdGraph* G : D.Graphs)
				{
					Info += TEXT(" ") + G->GetName();
				}
			}
			if (BP->GeneratedClass)
			{
				Info += TEXT("\n    compiled functions:");
				for (TFieldIterator<UFunction> F(BP->GeneratedClass, EFieldIteratorFlags::ExcludeSuper); F; ++F)
				{
					Info += FString::Printf(TEXT(" %s%s"), *F->GetName(), F->GetSuperFunction() ? *(TEXT("<") + F->GetSuperFunction()->GetOuter()->GetName()) : TEXT(""));
				}
			}
		}
		UE_LOG(LogHNImport, Display, TEXT("%s %s: %s"), *Asset->GetClass()->GetName(), *Asset->GetPathName(), *Info);
	}

	int32 Saved = 0;
	for (UObject* Asset : Assets)
	{
		if (bCheckOnly)
		{
			continue;
		}
		if (SaveAsset(Asset))
		{
			Saved++;
		}
	}
	UE_LOG(LogHNImport, Display, TEXT("Saved %d of %d packages"), Saved, PackageNames.Num());
	return Saved;
}
