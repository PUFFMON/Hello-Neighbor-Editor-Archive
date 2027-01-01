#include "HelloNeighborReborn.h"
#if WITH_EDITOR
#include "Interfaces/IImageWrapper.h"
#include "Interfaces/IImageWrapperModule.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Materials/MaterialExpressionTextureSample.h"
#include "Materials/MaterialExpressionTextureSampleParameter2D.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionMultiply.h"
#include "Engine/Texture2D.h"
#include "Engine/TextureCube.h"
#include "Editor.h"
#include "ShaderCompiler.h"
#include "Materials/MaterialExpressionMaterialFunctionCall.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialFunction.h"
#include "Materials/MaterialExpressionFunctionInput.h"
#include "Materials/MaterialExpressionFunctionOutput.h"
#include "MaterialShared.h"
#include "RawMesh.h"
#include "LandscapeComponent.h"
#include "LandscapeProxy.h"
#include "LandscapeHeightfieldCollisionComponent.h"
#include "Engine/LightMapTexture2D.h"
#include "Engine/StaticMesh.h"
#include "StaticMeshResources.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimCompress.h"
#include "Sound/SoundWave.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundNode.h"
#include "VorbisAudioInfo.h"
#include "Interfaces/IAudioFormat.h"
#include "Engine/Polys.h"
#include "Engine/Brush.h"
#include "Model.h"
#include "Components/BrushComponent.h"
#include "PhysicsEngine/BodySetup.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Engine/Blueprint.h"

static FString GUncookRoot;
static FString GUncookMode;
static FString GUncookOnly;
static TArray<FString> GUncookLog;

static void ULog(const FString& S)
{
	GUncookLog.Add(S);
	UE_LOG(LogTemp, Display, TEXT("HNUncook: %s"), *S);
}

static bool SourceFromPlatformData(UTexture* Tex);
static bool SaveUncooked(UObject* Asset)
{
	UPackage* Pkg = Asset->GetOutermost();
	Pkg->FullyLoad();
	{
		TArray<UObject*> Inner;
		GetObjectsWithOuter(Pkg, Inner, true);
		for (UObject* O : Inner)
			if (UTexture* T = (Cast<UTexture2D>(O) || Cast<UTextureCube>(O)) ? Cast<UTexture>(O) : nullptr)
				if (T->Source.GetSizeX() == 0 && !SourceFromPlatformData(T)) { ULog(FString::Printf(TEXT("kept cooked, texture without source: %s"), *T->GetPathName())); return false; }
	}
	Pkg->ClearPackageFlags(PKG_FilterEditorOnly);
	Pkg->MarkPackageDirty();
	const FString File = FPackageName::LongPackageNameToFilename(Pkg->GetName(), FPackageName::GetAssetPackageExtension());
	ResetLoaders(Pkg);
	const bool bOk = UPackage::SavePackage(Pkg, Asset, RF_Standalone, *File, GWarn, nullptr, false, true, SAVE_NoError);
	if (!bOk) ULog(FString::Printf(TEXT("save failed %s"), *Pkg->GetName()));
	return bOk;
}

static bool LoadImageFile(const FString& File, TArray<uint8>& OutBGRA, int32& W, int32& H)
{
	TArray<uint8> Bytes;
	if (!FFileHelper::LoadFileToArray(Bytes, *File)) return false;
	IImageWrapperModule& M = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
	IImageWrapperPtr Img = M.CreateImageWrapper(EImageFormat::PNG);
	if (!Img.IsValid() || !Img->SetCompressed(Bytes.GetData(), Bytes.Num())) return false;
	const TArray<uint8>* Raw = nullptr;
	if (!Img->GetRaw(ERGBFormat::BGRA, 8, Raw) || !Raw) return false;
	OutBGRA = *Raw;
	W = Img->GetWidth();
	H = Img->GetHeight();
	return true;
}

static FString ObjectPathFor(const FString& Rel)
{
	FString P = TEXT("/Game/") + Rel;
	const FString Name = FPaths::GetBaseFilename(P);
	return FPaths::GetPath(P) / Name + TEXT(".") + Name;
}

static void RunTextures()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *(GUncookRoot / TEXT("Game")), TEXT("*.png"), true, false);
	int32 Done = 0, Skipped = 0, Failed = 0;
	for (const FString& F : Files)
	{
		FString Rel = F.RightChop((GUncookRoot / TEXT("Game/")).Len());
		Rel = FPaths::GetPath(Rel) / FPaths::GetBaseFilename(Rel);
		if (!GUncookOnly.IsEmpty() && !Rel.Contains(GUncookOnly)) continue;
		const FString Pkg = TEXT("/Game/") + Rel;
		if (!FPackageName::DoesPackageExist(Pkg)) { ++Skipped; continue; }
		UTexture2D* T = LoadObject<UTexture2D>(nullptr, *ObjectPathFor(Rel), nullptr, LOAD_NoWarn);
		if (!T) { ++Skipped; continue; }
		if (T->Source.GetSizeX() > 0 && !T->GetOutermost()->HasAnyPackageFlags(PKG_FilterEditorOnly)) { ++Skipped; continue; }
		TArray<uint8> Px; int32 W = 0, H = 0;
		if (!LoadImageFile(F, Px, W, H)) { ++Failed; ULog(FString::Printf(TEXT("decode failed %s"), *F)); continue; }
		T->Source.Init(W, H, 1, 1, TSF_BGRA8, Px.GetData());
		if (!FMath::IsPowerOfTwo(W) || !FMath::IsPowerOfTwo(H)) T->MipGenSettings = TMGS_NoMipmaps;
		if (SaveUncooked(T)) ++Done; else ++Failed;
		if ((Done % 50) == 0) { CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS); ULog(FString::Printf(TEXT("textures %d"), Done)); }
	}
	ULog(FString::Printf(TEXT("textures done %d skipped %d failed %d"), Done, Skipped, Failed));
}

enum class ESlot { BaseColor, Normal, Roughness, Metallic, Specular, Emissive, Opacity, AO, None };

static ESlot Classify(FString N)
{
	N = N.ToLower();
	if (N.Contains(TEXT("norm")) || N.EndsWith(TEXT("_n")) || N.Contains(TEXT("bump"))) return ESlot::Normal;
	if (N.Contains(TEXT("rough")) || N.Contains(TEXT("gloss"))) return ESlot::Roughness;
	if (N.Contains(TEXT("metal"))) return ESlot::Metallic;
	if (N.Contains(TEXT("spec"))) return ESlot::Specular;
	if (N.Contains(TEXT("emis")) || N.Contains(TEXT("glow")) || N.Contains(TEXT("light"))) return ESlot::Emissive;
	if (N.Contains(TEXT("opac")) || N.Contains(TEXT("alpha")) || N.Contains(TEXT("mask")) || N.Contains(TEXT("transp"))) return ESlot::Opacity;
	if (N.Contains(TEXT("ao")) || N.Contains(TEXT("occl"))) return ESlot::AO;
	if (N.Contains(TEXT("diff")) || N.Contains(TEXT("albedo")) || N.Contains(TEXT("color")) || N.Contains(TEXT("colour")) || N.Contains(TEXT("base")) || N.Contains(TEXT("tex")) || N.Contains(TEXT("tint"))) return ESlot::BaseColor;
	return ESlot::None;
}

static void Link(FExpressionInput& In, UMaterialExpression* E, int32 Out)
{
	In.Expression = E;
	In.OutputIndex = Out;
	TArray<FExpressionOutput>& O = E->GetOutputs();
	if (O.IsValidIndex(Out)) { In.Mask = O[Out].Mask; In.MaskR = O[Out].MaskR; In.MaskG = O[Out].MaskG; In.MaskB = O[Out].MaskB; In.MaskA = O[Out].MaskA; }
}

static UMaterialExpression* Mul(UMaterial* M, UMaterialExpression* A, int32 AOut, UMaterialExpression* B, int32 BOut, int32 X, int32 Y)
{
	UMaterialExpressionMultiply* E = NewObject<UMaterialExpressionMultiply>(M, NAME_None, RF_Transactional);
	E->Material = M;
	E->MaterialExpressionEditorX = X;
	E->MaterialExpressionEditorY = Y;
	Link(E->A, A, AOut);
	Link(E->B, B, BOut);
	M->Expressions.Add(E);
	return E;
}

static int32 RebuildGraph(UMaterial* M)
{
	struct FSrc { UMaterialExpression* E; int32 ScalarOut; int32 ColorOut; };
	TMap<int32, FSrc> Tex, Sca, Vec;
	int32 Free = 0;
	UMaterialExpression* FirstTex = nullptr;
	for (UMaterialExpression* E : M->Expressions)
	{
		if (!E) continue;
		if (UMaterialExpressionTextureSample* S = Cast<UMaterialExpressionTextureSample>(E))
		{
			FString Key = S->Texture ? S->Texture->GetName() : FString();
			if (UMaterialExpressionTextureSampleParameter* P = Cast<UMaterialExpressionTextureSampleParameter>(E)) Key = P->ParameterName.ToString() + TEXT(" ") + Key;
			ESlot Slot = Classify(Key);
			if (S->Texture && S->Texture->CompressionSettings == TC_Normalmap) Slot = ESlot::Normal;
			if (Slot == ESlot::None) Slot = FirstTex ? ESlot::None : ESlot::BaseColor;
			if (!FirstTex) FirstTex = E;
			if (Slot != ESlot::None && !Tex.Contains((int32)Slot)) Tex.Add((int32)Slot, { E, 1, 0 });
		}
		else if (UMaterialExpressionScalarParameter* P = Cast<UMaterialExpressionScalarParameter>(E))
		{
			const ESlot Slot = Classify(P->ParameterName.ToString());
			if (Slot != ESlot::None && !Sca.Contains((int32)Slot)) Sca.Add((int32)Slot, { E, 0, 0 });
		}
		else if (UMaterialExpressionVectorParameter* V = Cast<UMaterialExpressionVectorParameter>(E))
		{
			const ESlot Slot = Classify(V->ParameterName.ToString());
			if (Slot != ESlot::None && !Vec.Contains((int32)Slot)) Vec.Add((int32)Slot, { E, 0, 0 });
		}
	}
	int32 Made = 0;
	int32 Y = 0;
	auto Scalar = [&](FExpressionInput& In, ESlot Slot)
	{
		if (In.Expression) return;
		FSrc* T = Tex.Find((int32)Slot);
		FSrc* S = Sca.Find((int32)Slot);
		if (T && S) Link(In, Mul(M, T->E, 1, S->E, 0, -250, Y += 120), 0);
		else if (T) Link(In, T->E, 1);
		else if (S) Link(In, S->E, 0);
		else return;
		++Made;
	};
	if (!M->BaseColor.Expression)
	{
		FSrc* T = Tex.Find((int32)ESlot::BaseColor);
		FSrc* V = Vec.Find((int32)ESlot::BaseColor);
		if (T && V) { Link(M->BaseColor, Mul(M, T->E, 0, V->E, 0, -250, Y += 120), 0); ++Made; }
		else if (T) { Link(M->BaseColor, T->E, 0); ++Made; }
		else if (V) { Link(M->BaseColor, V->E, 0); ++Made; }
	}
	if (!M->Normal.Expression) if (FSrc* T = Tex.Find((int32)ESlot::Normal)) { Link(M->Normal, T->E, 0); ++Made; }
	Scalar(M->Roughness, ESlot::Roughness);
	Scalar(M->Metallic, ESlot::Metallic);
	Scalar(M->Specular, ESlot::Specular);
	Scalar(M->AmbientOcclusion, ESlot::AO);
	if (!M->EmissiveColor.Expression)
	{
		FSrc* T = Tex.Find((int32)ESlot::Emissive);
		FSrc* V = Vec.Find((int32)ESlot::Emissive);
		FSrc* S = Sca.Find((int32)ESlot::Emissive);
		UMaterialExpression* E = T ? T->E : (V ? V->E : nullptr);
		if (E && S) { Link(M->EmissiveColor, Mul(M, E, 0, S->E, 0, -250, Y += 120), 0); ++Made; }
		else if (E) { Link(M->EmissiveColor, E, 0); ++Made; }
	}
	const bool bMasked = M->BlendMode == BLEND_Masked;
	const bool bTrans = M->BlendMode == BLEND_Translucent || M->BlendMode == BLEND_Additive || M->BlendMode == BLEND_Modulate;
	FExpressionInput& OpIn = bMasked ? (FExpressionInput&)M->OpacityMask : (FExpressionInput&)M->Opacity;
	if ((bMasked || bTrans) && !OpIn.Expression)
	{
		FSrc* T = Tex.Find((int32)ESlot::Opacity);
		FSrc* S = Sca.Find((int32)ESlot::Opacity);
		FSrc* B = Tex.Find((int32)ESlot::BaseColor);
		if (T && S) Link(OpIn, Mul(M, T->E, 1, S->E, 0, -250, Y += 120), 0);
		else if (T) Link(OpIn, T->E, 1);
		else if (B && S) Link(OpIn, Mul(M, B->E, 4, S->E, 0, -250, Y += 120), 0);
		else if (B) Link(OpIn, B->E, 4);
		else if (S) Link(OpIn, S->E, 0);
		if (OpIn.Expression) ++Made;
	}
	return Made;
}

static void RunMaterials()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *(GUncookRoot / TEXT("Game")), TEXT("*.mat"), true, false);
	int32 Mats = 0, Insts = 0, Links = 0, Failed = 0;
	for (int32 Pass = 0; Pass < 2; ++Pass)
	for (const FString& F : Files)
	{
		FString Rel = F.RightChop((GUncookRoot / TEXT("Game/")).Len());
		Rel = FPaths::GetPath(Rel) / FPaths::GetBaseFilename(Rel);
		if (!GUncookOnly.IsEmpty() && !Rel.Contains(GUncookOnly)) continue;
		if (!FPackageName::DoesPackageExist(TEXT("/Game/") + Rel)) continue;
		UObject* O = LoadObject<UObject>(nullptr, *ObjectPathFor(Rel), nullptr, LOAD_NoWarn);
		if (!O || !O->GetOutermost()->HasAnyPackageFlags(PKG_FilterEditorOnly)) continue;
		if (UMaterial* M = Cast<UMaterial>(O))
		{
			if (Pass != 0) continue;
			M->Expressions.Remove(nullptr);
			const int32 N = RebuildGraph(M);
			Links += N;
			ULog(FString::Printf(TEXT("material %s: %d nodes kept, %d links rebuilt"), *Rel, M->Expressions.Num(), N));
			if (SaveUncooked(M)) ++Mats; else ++Failed;
		}
		else if (UMaterialInstanceConstant* I = Cast<UMaterialInstanceConstant>(O))
		{
			if (Pass != 1) continue;
			if (SaveUncooked(I)) ++Insts; else ++Failed;
		}
		if (((Mats + Insts) % 40) == 0) CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
	ULog(FString::Printf(TEXT("materials %d (links %d), instances %d, failed %d"), Mats, Links, Insts, Failed));
}

static bool MeshFromRender(UStaticMesh* SM)
{
	if (!SM->RenderData || SM->RenderData->LODResources.Num() == 0) return false;
	SM->SourceModels.Empty();
	SM->SectionInfoMap.Clear();
	for (int32 LodIdx = 0; LodIdx < SM->RenderData->LODResources.Num(); ++LodIdx)
	{
		FStaticMeshLODResources& LOD = SM->RenderData->LODResources[LodIdx];
		const int32 NumV = LOD.PositionVertexBuffer.GetNumVertices();
		if (NumV == 0 || LOD.VertexBuffer.GetNumVertices() != (uint32)NumV) return false;
		TArray<uint32> Indices;
		LOD.IndexBuffer.GetCopy(Indices);
		if (Indices.Num() == 0) return false;
		FRawMesh Raw;
		Raw.VertexPositions.SetNum(NumV);
		for (int32 V = 0; V < NumV; ++V) Raw.VertexPositions[V] = LOD.PositionVertexBuffer.VertexPosition(V);
		const int32 NumUV = LOD.VertexBuffer.GetNumTexCoords();
		const bool bColors = LOD.ColorVertexBuffer.GetNumVertices() == (uint32)NumV;
		for (int32 S = 0; S < LOD.Sections.Num(); ++S)
		{
			const FStaticMeshSection& Sec = LOD.Sections[S];
			for (uint32 T = 0; T < Sec.NumTriangles; ++T)
			{
				Raw.FaceMaterialIndices.Add(S);
				Raw.FaceSmoothingMasks.Add(1);
				for (int32 C = 0; C < 3; ++C)
				{
					const uint32 Vi = Indices[Sec.FirstIndex + T * 3 + C];
					Raw.WedgeIndices.Add(Vi);
					const FVector TX = LOD.VertexBuffer.VertexTangentX(Vi);
					const FVector TZ = LOD.VertexBuffer.VertexTangentZ(Vi);
					Raw.WedgeTangentX.Add(TX);
					Raw.WedgeTangentY.Add(LOD.VertexBuffer.VertexTangentY(Vi));
					Raw.WedgeTangentZ.Add(TZ);
					for (int32 U = 0; U < NumUV && U < MAX_MESH_TEXTURE_COORDS; ++U) Raw.WedgeTexCoords[U].Add(LOD.VertexBuffer.GetVertexUV(Vi, U));
					if (bColors) Raw.WedgeColors.Add(LOD.ColorVertexBuffer.VertexColor(Vi));
				}
			}
			FMeshSectionInfo Info(Sec.MaterialIndex);
			Info.bEnableCollision = Sec.bEnableCollision;
			Info.bCastShadow = Sec.bCastShadow;
			SM->SectionInfoMap.Set(LodIdx, S, Info);
		}
		if (!Raw.IsValidOrFixable()) return false;
		FStaticMeshSourceModel* Src = new(SM->SourceModels) FStaticMeshSourceModel();
		Src->BuildSettings.bRecomputeNormals = false;
		Src->BuildSettings.bRecomputeTangents = false;
		Src->BuildSettings.bRemoveDegenerates = false;
		Src->BuildSettings.bGenerateLightmapUVs = false;
		Src->BuildSettings.bUseFullPrecisionUVs = true;
		Src->ScreenSize = SM->RenderData->ScreenSize[LodIdx];
		Src->RawMeshBulkData->SaveRawMesh(Raw);
	}
	return true;
}

static bool AnimFromCompressed(UAnimSequence* A)
{
	const int32 NumFrames = FMath::Max(A->NumFrames, 1);
	const TArray<FTrackToSkeletonMap>& Map = A->CompressedTrackToSkeletonMapTable.Num() ? A->CompressedTrackToSkeletonMapTable : A->TrackToSkeletonMapTable;
	if (Map.Num() == 0) return false;
	TArray<FRawAnimSequenceTrack> Raw;
	Raw.SetNum(Map.Num());
	for (int32 T = 0; T < Map.Num(); ++T)
	{
		FRawAnimSequenceTrack& Tr = Raw[T];
		for (int32 F = 0; F < NumFrames; ++F)
		{
			const float Time = NumFrames > 1 ? A->SequenceLength * F / (NumFrames - 1) : 0.0f;
			FTransform X;
			A->GetBoneTransform(X, T, Time, false);
			Tr.PosKeys.Add(X.GetTranslation());
			Tr.RotKeys.Add(X.GetRotation());
			Tr.ScaleKeys.Add(X.GetScale3D());
		}
	}
	A->RawAnimationData = Raw;
	A->TrackToSkeletonMapTable = Map;
	A->AnimationTrackNames.Empty();
	if (USkeleton* Sk = A->GetSkeleton())
		for (const FTrackToSkeletonMap& M : Map)
			A->AnimationTrackNames.Add(Sk->GetReferenceSkeleton().IsValidIndex(M.BoneTreeIndex) ? Sk->GetReferenceSkeleton().GetBoneName(M.BoneTreeIndex) : NAME_None);
	A->SourceRawAnimationData.Empty();
	A->RawDataGuid = FGuid::NewGuid();
	return true;
}

static bool WaveFromOgg(USoundWave* W)
{
	if (W->RawData.GetBulkDataSize() > 0) return true;
	FByteBulkData* Ogg = W->CompressedFormatData.Contains(TEXT("OGG")) ? &W->CompressedFormatData.GetFormat(TEXT("OGG")) : nullptr;
	if (!Ogg || Ogg->GetBulkDataSize() <= 0) return false;
	TArray<uint8> Src;
	Src.SetNumUninitialized(Ogg->GetBulkDataSize());
	const void* P = Ogg->LockReadOnly();
	FMemory::Memcpy(Src.GetData(), P, Src.Num());
	Ogg->Unlock();
	FVorbisAudioInfo Info;
	FSoundQualityInfo Q;
	FMemory::Memzero(Q);
	if (!Info.ReadCompressedInfo(Src.GetData(), Src.Num(), &Q) || Q.SampleDataSize == 0) return false;
	TArray<uint8> Pcm;
	Pcm.SetNumZeroed(Q.SampleDataSize);
	Info.ExpandFile(Pcm.GetData(), &Q);
	TArray<uint8> Wav;
	FMemoryWriter Ar(Wav);
	auto W32 = [&](uint32 V) { Ar << V; };
	auto W16 = [&](uint16 V) { Ar << V; };
	Ar.Serialize((void*)"RIFF", 4); W32(36 + Pcm.Num()); Ar.Serialize((void*)"WAVE", 4);
	Ar.Serialize((void*)"fmt ", 4); W32(16); W16(1); W16((uint16)Q.NumChannels); W32(Q.SampleRate); W32(Q.SampleRate * Q.NumChannels * 2); W16((uint16)(Q.NumChannels * 2)); W16(16);
	Ar.Serialize((void*)"data", 4); W32(Pcm.Num()); Ar.Serialize(Pcm.GetData(), Pcm.Num());
	W->RawData.Lock(LOCK_READ_WRITE);
	void* D = W->RawData.Realloc(Wav.Num());
	FMemory::Memcpy(D, Wav.GetData(), Wav.Num());
	W->RawData.Unlock();
	W->NumChannels = Q.NumChannels;
	W->SampleRate = Q.SampleRate;
	W->CompressedFormatData.FlushData();
	return true;
}

static bool CueGraph(USoundCue* Cue)
{
	FModuleManager::Get().LoadModule(TEXT("AudioEditor"));
	TArray<USoundNode*> Nodes;
	if (Cue->FirstNode) Cue->RecursiveFindAllNodes(Cue->FirstNode, Nodes);
	Cue->AllNodes.Empty();
	Cue->CreateGraph();
	if (!Cue->SoundCueGraph) return false;
	for (USoundNode* N : Nodes)
	{
		if (!N) continue;
		Cue->AllNodes.AddUnique(N);
		Cue->SetupSoundNode(N, false);
	}
	Cue->LinkGraphNodesFromSoundNodes();
	return true;
}

static void RunRest()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	TMap<FString, int32> Done, Fail;
	int32 Count = 0;
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		{
			TUniquePtr<FArchive> R(IFileManager::Get().CreateFileReader(*F));
			if (!R) continue;
			FPackageFileSummary Sum;
			*R << Sum;
			if (!(Sum.PackageFlags & PKG_FilterEditorOnly)) continue;
		}
		const FString Short = FPackageName::GetShortName(Pkg);
		UObject* O = LoadObject<UObject>(nullptr, *(Pkg + TEXT(".") + Short), nullptr, LOAD_NoWarn);
		if (!O) { Fail.FindOrAdd(TEXT("notfound"))++; ULog(FString::Printf(TEXT("no main asset %s"), *Pkg)); continue; }
		const FString Cls = O->GetClass()->GetName();
		bool bOk = true;
		if (UStaticMesh* SM = Cast<UStaticMesh>(O)) bOk = MeshFromRender(SM);
		else if (UAnimSequence* AS = Cast<UAnimSequence>(O)) bOk = AnimFromCompressed(AS);
		else if (USoundWave* SW = Cast<USoundWave>(O)) bOk = WaveFromOgg(SW);
		else if (USoundCue* SC = Cast<USoundCue>(O)) bOk = CueGraph(SC);
		else if (Cast<UWorld>(O) || Cast<UBlueprint>(O)) { Fail.FindOrAdd(Cls + TEXT(" (skipped)"))++; continue; }
		if (bOk) bOk = SaveUncooked(O);
		if (bOk) Done.FindOrAdd(Cls)++; else { Fail.FindOrAdd(Cls)++; ULog(FString::Printf(TEXT("failed %s %s"), *Cls, *Pkg)); }
		if ((++Count % 40) == 0) { CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS); ULog(FString::Printf(TEXT("rest %d"), Count)); }
	}
	for (auto& K : Done) ULog(FString::Printf(TEXT("uncooked %s: %d"), *K.Key, K.Value));
	for (auto& K : Fail) ULog(FString::Printf(TEXT("not uncooked %s: %d"), *K.Key, K.Value));
}

static void DecodeColor565(uint16 C, uint8* Out)
{
	Out[2] = (uint8)(((C >> 11) & 31) * 255 / 31);
	Out[1] = (uint8)(((C >> 5) & 63) * 255 / 63);
	Out[0] = (uint8)((C & 31) * 255 / 31);
	Out[3] = 255;
}

static void DecodeBC1Block(const uint8* B, uint8 Px[16][4], bool bAlpha)
{
	const uint16 C0 = B[0] | (B[1] << 8), C1 = B[2] | (B[3] << 8);
	uint8 Pal[4][4];
	DecodeColor565(C0, Pal[0]);
	DecodeColor565(C1, Pal[1]);
	for (int32 I = 0; I < 3; ++I)
	{
		if (C0 > C1 || !bAlpha) { Pal[2][I] = (uint8)((2 * Pal[0][I] + Pal[1][I]) / 3); Pal[3][I] = (uint8)((Pal[0][I] + 2 * Pal[1][I]) / 3); }
		else { Pal[2][I] = (uint8)((Pal[0][I] + Pal[1][I]) / 2); Pal[3][I] = 0; }
	}
	Pal[2][3] = 255;
	Pal[3][3] = (C0 > C1 || !bAlpha) ? 255 : 0;
	const uint32 Bits = B[4] | (B[5] << 8) | (B[6] << 16) | ((uint32)B[7] << 24);
	for (int32 P = 0; P < 16; ++P) FMemory::Memcpy(Px[P], Pal[(Bits >> (2 * P)) & 3], 4);
}

static void DecodeAlphaBlock(const uint8* B, uint8 Out[16])
{
	uint8 A[8];
	A[0] = B[0]; A[1] = B[1];
	if (A[0] > A[1]) for (int32 I = 1; I < 7; ++I) A[I + 1] = (uint8)(((7 - I) * A[0] + I * A[1]) / 7);
	else { for (int32 I = 1; I < 5; ++I) A[I + 1] = (uint8)(((5 - I) * A[0] + I * A[1]) / 5); A[6] = 0; A[7] = 255; }
	uint64 Bits = 0;
	for (int32 I = 0; I < 6; ++I) Bits |= (uint64)B[2 + I] << (8 * I);
	for (int32 P = 0; P < 16; ++P) Out[P] = A[(Bits >> (3 * P)) & 7];
}

static bool DecodeMip(EPixelFormat Fmt, const uint8* Src, int32 W, int32 H, TArray<uint8>& Out)
{
	Out.SetNumZeroed(W * H * 4);
	if (Fmt == PF_B8G8R8A8) { FMemory::Memcpy(Out.GetData(), Src, W * H * 4); return true; }
	if (Fmt == PF_G8) { for (int32 I = 0; I < W * H; ++I) { Out[I * 4] = Out[I * 4 + 1] = Out[I * 4 + 2] = Src[I]; Out[I * 4 + 3] = 255; } return true; }
	const bool bBC1 = Fmt == PF_DXT1, bBC3 = Fmt == PF_DXT5, bBC5 = Fmt == PF_BC5, bBC4 = Fmt == PF_BC4;
	if (!bBC1 && !bBC3 && !bBC5 && !bBC4) return false;
	const int32 BlockBytes = (bBC1 || bBC4) ? 8 : 16;
	const int32 BW = FMath::Max(1, (W + 3) / 4), BH = FMath::Max(1, (H + 3) / 4);
	for (int32 By = 0; By < BH; ++By)
		for (int32 Bx = 0; Bx < BW; ++Bx)
		{
			const uint8* B = Src + (By * BW + Bx) * BlockBytes;
			uint8 Px[16][4];
			if (bBC1) DecodeBC1Block(B, Px, true);
			else if (bBC3) { uint8 A[16]; DecodeAlphaBlock(B, A); DecodeBC1Block(B + 8, Px, false); for (int32 P = 0; P < 16; ++P) Px[P][3] = A[P]; }
			else if (bBC4) { uint8 R[16]; DecodeAlphaBlock(B, R); for (int32 P = 0; P < 16; ++P) { Px[P][0] = Px[P][1] = Px[P][2] = R[P]; Px[P][3] = 255; } }
			else
			{
				uint8 R[16], G[16];
				DecodeAlphaBlock(B, R);
				DecodeAlphaBlock(B + 8, G);
				for (int32 P = 0; P < 16; ++P)
				{
					const float X = R[P] / 127.5f - 1.0f, Y = G[P] / 127.5f - 1.0f;
					const float Z = FMath::Sqrt(FMath::Max(0.0f, 1.0f - X * X - Y * Y));
					Px[P][2] = R[P]; Px[P][1] = G[P]; Px[P][0] = (uint8)FMath::Clamp(FMath::RoundToInt((Z + 1.0f) * 127.5f), 0, 255); Px[P][3] = 255;
				}
			}
			for (int32 Py = 0; Py < 4; ++Py)
				for (int32 Pxx = 0; Pxx < 4; ++Pxx)
				{
					const int32 X = Bx * 4 + Pxx, Y = By * 4 + Py;
					if (X < W && Y < H) FMemory::Memcpy(&Out[(Y * W + X) * 4], Px[Py * 4 + Pxx], 4);
				}
		}
	return true;
}

static bool SourceFromPlatformData(UTexture* Tex)
{
	if (Tex->Source.GetSizeX() > 0) return true;
	if (UTexture2D* T = Cast<UTexture2D>(Tex))
	{
		FTexturePlatformData* PD = T->PlatformData;
		if (!PD || PD->Mips.Num() == 0) return false;
		const bool bAllMips = T->LODGroup == TEXTUREGROUP_Terrain_Heightmap || T->LODGroup == TEXTUREGROUP_Terrain_Weightmap;
		TArray<uint8> All;
		int32 Mips = 0;
		for (int32 M = 0; M < PD->Mips.Num(); ++M)
		{
			FTexture2DMipMap& Mip = PD->Mips[M];
			if (Mip.BulkData.GetBulkDataSize() <= 0) { if (M == 0) return false; break; }
			const uint8* Src = (const uint8*)Mip.BulkData.LockReadOnly();
			TArray<uint8> Px;
			const bool bOk = DecodeMip(PD->PixelFormat, Src, Mip.SizeX, Mip.SizeY, Px);
			Mip.BulkData.Unlock();
			if (!bOk) { ULog(FString::Printf(TEXT("cannot decode %s format %d"), *T->GetPathName(), (int32)PD->PixelFormat)); return false; }
			All.Append(Px);
			++Mips;
			if (!bAllMips) break;
			if (Mip.SizeX == 1 && Mip.SizeY == 1) break;
		}
		T->Source.Init(PD->SizeX, PD->SizeY, 1, Mips, TSF_BGRA8, All.GetData());
		if (Mips == 1 && (!FMath::IsPowerOfTwo(PD->SizeX) || !FMath::IsPowerOfTwo(PD->SizeY))) T->MipGenSettings = TMGS_NoMipmaps;
		return true;
	}
	if (UTextureCube* C = Cast<UTextureCube>(Tex))
	{
		FTexturePlatformData* PD = C->PlatformData;
		if (!PD || PD->Mips.Num() == 0) return false;
		FTexture2DMipMap& Mip = PD->Mips[0];
		if (Mip.BulkData.GetBulkDataSize() <= 0) return false;
		const int32 W = Mip.SizeX, H = Mip.SizeY;
		const int32 FaceBytes = Mip.BulkData.GetBulkDataSize() / 6;
		const uint8* Src = (const uint8*)Mip.BulkData.LockReadOnly();
		TArray<uint8> All;
		bool bOk = true;
		ETextureSourceFormat SF = TSF_BGRA8;
		for (int32 F = 0; F < 6 && bOk; ++F)
		{
			if (PD->PixelFormat == PF_FloatRGBA) { SF = TSF_RGBA16F; All.Append(Src + F * FaceBytes, FaceBytes); continue; }
			TArray<uint8> Px;
			bOk = DecodeMip(PD->PixelFormat, Src + F * FaceBytes, W, H, Px);
			All.Append(Px);
		}
		Mip.BulkData.Unlock();
		if (!bOk) { ULog(FString::Printf(TEXT("cannot decode cube %s format %d"), *C->GetPathName(), (int32)PD->PixelFormat)); return false; }
		C->Source.Init(W, H, 6, 1, SF, All.GetData());
		return true;
	}
	return false;
}

static void RunMaps()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.umap"), true, false);
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UPackage* P = LoadPackage(nullptr, *Pkg, LOAD_NoWarn);
		if (!P || !P->HasAnyPackageFlags(PKG_FilterEditorOnly)) continue;
		P->FullyLoad();
		UWorld* World = UWorld::FindWorldInPackage(P);
		if (!World) { ULog(FString::Printf(TEXT("no world in %s"), *Pkg)); continue; }
		int32 Fixed = 0, Bad = 0;
		TArray<UObject*> Inner;
		GetObjectsWithOuter(P, Inner, true);
		for (UObject* O : Inner)
			if (UTexture* T = (Cast<UTexture2D>(O) || Cast<UTextureCube>(O)) ? Cast<UTexture>(O) : nullptr)
			{
				if (T->Source.GetSizeX() > 0) continue;
				if (SourceFromPlatformData(T)) ++Fixed; else { ++Bad; ULog(FString::Printf(TEXT("map texture without source %s"), *T->GetPathName())); }
			}
		P->ClearPackageFlags(PKG_FilterEditorOnly);
		P->MarkPackageDirty();
		ResetLoaders(P);
		const bool bOk = UPackage::SavePackage(P, World, RF_NoFlags, *F, GWarn, nullptr, false, true, SAVE_NoError);
		ULog(FString::Printf(TEXT("map %s: %d embedded textures restored, %d without source, saved %d"), *Pkg, Fixed, Bad, bOk ? 1 : 0));
		CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
}

static void RunFixSources()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	int32 Fixed = 0;
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UTexture* T = LoadObject<UTexture>(nullptr, *(Pkg + TEXT(".") + FPackageName::GetShortName(Pkg)), nullptr, LOAD_NoWarn | LOAD_Quiet);
		if (!T || T->Source.GetSizeX() > 0) continue;
		if (SourceFromPlatformData(T) && SaveUncooked(T)) { ++Fixed; ULog(FString::Printf(TEXT("source rebuilt from cooked mips: %s"), *Pkg)); }
		else ULog(FString::Printf(TEXT("texture still without source: %s"), *Pkg));
	}
	ULog(FString::Printf(TEXT("textures given source from cooked data: %d"), Fixed));
}

static void RunMatCheck()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	TArray<UMaterialInterface*> Mats;
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		const FString H = Pkg + TEXT(".") + FPackageName::GetShortName(Pkg);
		UObject* O = LoadObject<UObject>(nullptr, *H, nullptr, LOAD_NoWarn | LOAD_Quiet);
		if (UMaterial* M = Cast<UMaterial>(O)) { M->ForceRecompileForRendering(); Mats.Add(M); }
	}
	if (GShaderCompilingManager) GShaderCompilingManager->FinishAllCompilation();
	int32 Bad = 0;
	for (UMaterialInterface* MI : Mats)
	{
		UMaterial* M = Cast<UMaterial>(MI);
		FMaterialResource* R = M ? M->GetMaterialResource(ERHIFeatureLevel::SM5) : nullptr;
		if (!R) continue;
		const TArray<FString>& E = R->GetCompileErrors();
		if (E.Num() == 0) continue;
		++Bad;
		ULog(FString::Printf(TEXT("BROKEN %s"), *M->GetPathName()));
		for (const FString& S : E) ULog(TEXT("    ") + S);
	}
	ULog(FString::Printf(TEXT("materials checked %d, broken %d"), Mats.Num(), Bad));
}

static FString ExprDesc(UMaterialExpression* E)
{
	if (!E) return TEXT("null");
	FString S = E->GetName() + TEXT(" [") + E->GetClass()->GetName().Replace(TEXT("MaterialExpression"), TEXT("")) + TEXT("]");
	if (UMaterialExpressionTextureSample* T = Cast<UMaterialExpressionTextureSample>(E)) S += FString::Printf(TEXT(" tex=%s sampler=%d mip=%d"), T->Texture ? *T->Texture->GetName() : TEXT("none"), (int32)T->SamplerType, (int32)T->MipValueMode);
	if (UMaterialExpressionParameter* P = Cast<UMaterialExpressionParameter>(E)) S += TEXT(" param=") + P->ParameterName.ToString();
	if (UMaterialExpressionTextureSampleParameter* P = Cast<UMaterialExpressionTextureSampleParameter>(E)) S += TEXT(" param=") + P->ParameterName.ToString();
	if (UMaterialExpressionScalarParameter* P = Cast<UMaterialExpressionScalarParameter>(E)) S += FString::Printf(TEXT(" default=%g"), P->DefaultValue);
	if (UMaterialExpressionVectorParameter* P = Cast<UMaterialExpressionVectorParameter>(E)) S += TEXT(" default=") + P->DefaultValue.ToString();
	if (UMaterialExpressionMaterialFunctionCall* F = Cast<UMaterialExpressionMaterialFunctionCall>(E)) S += TEXT(" func=") + (F->MaterialFunction ? F->MaterialFunction->GetPathName() : FString(TEXT("none")));
	if (UMaterialExpressionCustom* C = Cast<UMaterialExpressionCustom>(E)) S += TEXT(" code=") + C->Code.Left(200).Replace(TEXT("\n"), TEXT(" | "));
	return S;
}

static void DumpFunction(const FString& Path)
{
	UMaterialFunction* F = LoadObject<UMaterialFunction>(nullptr, *Path, nullptr, LOAD_NoWarn | LOAD_Quiet);
	if (!F) { ULog(TEXT("no function ") + Path); return; }
	ULog(TEXT("FUNCTION ") + Path);
	for (UMaterialExpression* E : F->FunctionExpressions)
	{
		if (UMaterialExpressionFunctionInput* I = Cast<UMaterialExpressionFunctionInput>(E)) ULog(FString::Printf(TEXT("  input %s type %d priority %d"), *I->InputName, (int32)I->InputType, I->SortPriority));
		if (UMaterialExpressionFunctionOutput* O = Cast<UMaterialExpressionFunctionOutput>(E)) ULog(FString::Printf(TEXT("  output %s priority %d"), *O->OutputName, O->SortPriority));
	}
	for (UMaterialExpression* E : F->FunctionExpressions)
	{
		if (!E) continue;
		ULog(TEXT("  NODE ") + ExprDesc(E));
		const TArray<FExpressionInput*> In = E->GetInputs();
		for (int32 i = 0; i < In.Num(); ++i) if (In[i] && In[i]->Expression) ULog(FString::Printf(TEXT("    in %s <- %s out %d"), *E->GetInputName(i), *In[i]->Expression->GetName(), In[i]->OutputIndex));
	}
}

static void RunMatDump()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UMaterial* M = LoadObject<UMaterial>(nullptr, *(Pkg + TEXT(".") + FPackageName::GetShortName(Pkg)), nullptr, LOAD_NoWarn | LOAD_Quiet);
		if (!M) continue;
		ULog(FString::Printf(TEXT("MATERIAL %s blend=%d shading=%d twosided=%d domain=%d"), *Pkg, (int32)M->BlendMode, (int32)M->GetShadingModel(), M->TwoSided ? 1 : 0, (int32)M->MaterialDomain));
		for (UMaterialExpression* E : M->Expressions)
		{
			if (!E) continue;
			ULog(TEXT("  NODE ") + ExprDesc(E));
			const TArray<FExpressionInput*> Ins = E->GetInputs();
			for (int32 i = 0; i < Ins.Num(); ++i)
				if (Ins[i] && Ins[i]->Expression) ULog(FString::Printf(TEXT("    in %s <- %s out %d"), *E->GetInputName(i), *Ins[i]->Expression->GetName(), Ins[i]->OutputIndex));
				else if (Ins[i] && Ins[i]->ExpressionName != NAME_None) ULog(FString::Printf(TEXT("    in %s <- MISSING %s"), *E->GetInputName(i), *Ins[i]->ExpressionName.ToString()));
		}
		for (int32 P = 0; P < MP_MAX; ++P)
		{
			FExpressionInput* In = M->GetExpressionInputForProperty((EMaterialProperty)P);
			if (In && In->Expression) ULog(FString::Printf(TEXT("  OUT %d <- %s out %d"), P, *In->Expression->GetName(), In->OutputIndex));
			else if (In && In->ExpressionName != NAME_None) ULog(FString::Printf(TEXT("  OUT %d <- MISSING %s"), P, *In->ExpressionName.ToString()));
		}
	}
}

static bool PatchSetProp(UObject* O, const FString& Prop, const FString& Value)
{
	UProperty* P = FindField<UProperty>(O->GetClass(), FName(*Prop));
	if (!P) { ULog(FString::Printf(TEXT("  no property %s on %s"), *Prop, *O->GetName())); return false; }
	if (!P->ImportText(*Value, P->ContainerPtrToValuePtr<void>(O), PPF_None, O)) { ULog(FString::Printf(TEXT("  bad value %s=%s"), *Prop, *Value)); return false; }
	return true;
}

static FExpressionInput* PatchFindInput(UMaterialExpression* E, const FString& Name)
{
	const TArray<FExpressionInput*> Ins = E->GetInputs();
	for (int32 i = 0; i < Ins.Num(); ++i)
	{
		FString N = E->GetInputName(i);
		int32 P;
		if (N.FindChar(TEXT('('), P)) N = N.Left(P).TrimTrailing();
		if (N.Equals(Name, ESearchCase::IgnoreCase)) return Ins[i];
	}
	if (Ins.Num() == 1) return Ins[0];
	return nullptr;
}

static void PatchDescribe(UMaterialExpression* E)
{
	FString S = E->GetName() + TEXT(" inputs:");
	const TArray<FExpressionInput*> Ins = E->GetInputs();
	for (int32 i = 0; i < Ins.Num(); ++i) S += TEXT(" [") + E->GetInputName(i) + TEXT("]");
	S += TEXT(" outputs:");
	TArray<FExpressionOutput>& Outs = E->GetOutputs();
	for (int32 i = 0; i < Outs.Num(); ++i) S += FString::Printf(TEXT(" %d=%s"), i, *Outs[i].OutputName);
	ULog(S);
}

static EMaterialProperty PatchProperty(const FString& N)
{
	static const TCHAR* Names[] = { TEXT("EmissiveColor"), TEXT("Opacity"), TEXT("OpacityMask"), TEXT("DiffuseColor"), TEXT("SpecularColor"), TEXT("BaseColor"), TEXT("Metallic"), TEXT("Specular"), TEXT("Roughness"), TEXT("Normal"), TEXT("WorldPositionOffset"), TEXT("WorldDisplacement"), TEXT("TessellationMultiplier"), TEXT("SubsurfaceColor"), TEXT("CustomData0"), TEXT("CustomData1"), TEXT("AmbientOcclusion"), TEXT("Refraction") };
	for (int32 i = 0; i < ARRAY_COUNT(Names); ++i) if (N.Equals(Names[i], ESearchCase::IgnoreCase)) return (EMaterialProperty)i;
	if (N.Equals(TEXT("PixelDepthOffset"), ESearchCase::IgnoreCase)) return MP_PixelDepthOffset;
	return MP_MAX;
}

static void PatchLink(FExpressionInput* In, UMaterialExpression* Src, int32 Out)
{
	In->Expression = Src;
	In->OutputIndex = Out;
	TArray<FExpressionOutput>& O = Src->GetOutputs();
	if (O.IsValidIndex(Out)) { In->Mask = O[Out].Mask; In->MaskR = O[Out].MaskR; In->MaskG = O[Out].MaskG; In->MaskB = O[Out].MaskB; In->MaskA = O[Out].MaskA; }
	else { In->Mask = 0; In->MaskR = In->MaskG = In->MaskB = In->MaskA = 0; }
}

static void RunPatch()
{
	FString File;
	FParse::Value(FCommandLine::Get(), TEXT("HNPatch="), File);
	TArray<FString> Lines;
	if (!FFileHelper::LoadANSITextFileToStrings(*File, nullptr, Lines)) { ULog(TEXT("no patch file ") + File); return; }
	UMaterial* Mat = nullptr;
	UMaterialFunction* Func = nullptr;
	TMap<FString, UMaterialExpression*> Ids;
	int32 Y = 0, Problems = 0;
	bool bNoSave = false;
	auto Finish = [&]()
	{
		if (Mat && !bNoSave) { Mat->PreEditChange(nullptr); Mat->PostEditChange(); SaveUncooked(Mat); ULog(TEXT("saved ") + Mat->GetPathName()); }
		if (Func && !bNoSave) { Func->PreEditChange(nullptr); Func->PostEditChange(); SaveUncooked(Func); ULog(TEXT("saved ") + Func->GetPathName()); }
		Mat = nullptr; Func = nullptr; Ids.Empty(); Y = 0;
	};
	auto Find = [&](const FString& Id) -> UMaterialExpression*
	{
		if (UMaterialExpression** E = Ids.Find(Id)) return *E;
		const TArray<UMaterialExpression*>& All = Mat ? Mat->Expressions : Func->FunctionExpressions;
		for (UMaterialExpression* E : All) if (E && E->GetName() == Id) return E;
		ULog(TEXT("  unknown node ") + Id); ++Problems;
		return nullptr;
	};
	for (FString L : Lines)
	{
		L = L.Trim().TrimTrailing();
		if (L.IsEmpty() || L.StartsWith(TEXT("#"))) continue;
		TArray<FString> A;
		L.ParseIntoArrayWS(A);
		const FString Cmd = A[0];
		if (Cmd == TEXT("material") || Cmd == TEXT("function"))
		{
			Finish();
			if (Cmd == TEXT("material")) Mat = LoadObject<UMaterial>(nullptr, *A[1]); else Func = LoadObject<UMaterialFunction>(nullptr, *A[1]);
			if (!Mat && !Func) { ULog(TEXT("cannot load ") + A[1]); ++Problems; }
			else ULog(TEXT("patching ") + A[1]);
			continue;
		}
		if (!Mat && !Func) continue;
		UObject* Outer = Mat ? (UObject*)Mat : (UObject*)Func;
		if (Cmd == TEXT("node") || Cmd == TEXT("call"))
		{
			UMaterialExpression* E = nullptr;
			if (Cmd == TEXT("call"))
			{
				UMaterialFunction* F = LoadObject<UMaterialFunction>(nullptr, *A[2]);
				if (!F) { ULog(TEXT("  no function ") + A[2]); ++Problems; continue; }
				UMaterialExpressionMaterialFunctionCall* C = NewObject<UMaterialExpressionMaterialFunctionCall>(Outer, NAME_None, RF_Transactional);
				C->Material = Mat; C->Function = Func;
				C->SetMaterialFunction(Func, nullptr, F);
				E = C;
			}
			else
			{
				UClass* Cls = FindObject<UClass>(ANY_PACKAGE, *(TEXT("MaterialExpression") + A[2]));
				if (!Cls) { ULog(TEXT("  no class ") + A[2]); ++Problems; continue; }
				E = NewObject<UMaterialExpression>(Outer, Cls, NAME_None, RF_Transactional);
				E->Material = Mat; E->Function = Func;
			}
			E->MaterialExpressionEditorX = -600;
			E->MaterialExpressionEditorY = (Y += 150);
			for (int32 i = 3; i < A.Num(); ++i)
			{
				int32 Eq;
				if (A[i].FindChar(TEXT('='), Eq)) PatchSetProp(E, A[i].Left(Eq), A[i].Mid(Eq + 1).Replace(TEXT("~"), TEXT(" ")));
			}
			if (Mat) Mat->Expressions.Add(E); else Func->FunctionExpressions.Add(E);
			if (UMaterialExpressionFunctionInput* FI = Cast<UMaterialExpressionFunctionInput>(E)) { if (!FI->Id.IsValid()) FI->Id = FGuid::NewGuid(); }
			if (UMaterialExpressionFunctionOutput* FO = Cast<UMaterialExpressionFunctionOutput>(E)) { if (!FO->Id.IsValid()) FO->Id = FGuid::NewGuid(); }
			Ids.Add(A[1], E);
			continue;
		}
		if (Cmd == TEXT("set") && A.Num() >= 4) { if (UMaterialExpression* E = Find(A[1])) PatchSetProp(E, A[2], A[3].Replace(TEXT("~"), TEXT(" "))); continue; }
		if (Cmd == TEXT("matset") && A.Num() >= 3 && Mat) { PatchSetProp(Mat, A[1], A[2]); continue; }
		if (Cmd == TEXT("nosave")) { bNoSave = true; continue; }
		if (Cmd == TEXT("heuristic") && Mat) { Mat->Expressions.Remove(nullptr); ULog(FString::Printf(TEXT("  heuristic links %d"), RebuildGraph(Mat))); continue; }
		if (Cmd == TEXT("describe")) { if (UMaterialExpression* E = Find(A[1])) PatchDescribe(E); continue; }
		if (Cmd == TEXT("link") && A.Num() >= 5)
		{
			UMaterialExpression* D = Find(A[1]);
			UMaterialExpression* S = Find(A[3]);
			if (!D || !S) continue;
			FExpressionInput* In = PatchFindInput(D, A[2].Replace(TEXT("~"), TEXT(" ")));
			if (!In) { ULog(FString::Printf(TEXT("  %s has no input %s"), *A[1], *A[2])); PatchDescribe(D); ++Problems; continue; }
			PatchLink(In, S, FCString::Atoi(*A[4]));
			continue;
		}
		if (Cmd == TEXT("unlink") && A.Num() >= 3)
		{
			if (UMaterialExpression* D = Find(A[1])) if (FExpressionInput* In = PatchFindInput(D, A[2].Replace(TEXT("~"), TEXT(" ")))) { In->Expression = nullptr; In->ExpressionName = NAME_None; }
			continue;
		}
		if (Cmd == TEXT("out") && A.Num() >= 3 && Mat)
		{
			const EMaterialProperty P = PatchProperty(A[1]);
			FExpressionInput* In = P != MP_MAX ? Mat->GetExpressionInputForProperty(P) : nullptr;
			if (!In) { ULog(TEXT("  no material output ") + A[1]); ++Problems; continue; }
			if (A[2] == TEXT("none")) { In->Expression = nullptr; In->ExpressionName = NAME_None; continue; }
			if (UMaterialExpression* S = Find(A[2])) PatchLink(In, S, A.Num() > 3 ? FCString::Atoi(*A[3]) : 0);
			continue;
		}
		ULog(TEXT("  unknown line: ") + L); ++Problems;
	}
	Finish();
	ULog(FString::Printf(TEXT("patch done, %d problems"), Problems));
}

static void RunNotifyTracks()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	int32 Fixed = 0;
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		UAnimSequenceBase* A = LoadObject<UAnimSequenceBase>(nullptr, *(Pkg + TEXT(".") + FPackageName::GetShortName(Pkg)), nullptr, LOAD_NoWarn | LOAD_Quiet);
		if (!A || A->GetOutermost()->HasAnyPackageFlags(PKG_FilterEditorOnly)) continue;
		int32 Need = 0;
		for (const FAnimNotifyEvent& N : A->Notifies) Need = FMath::Max(Need, N.TrackIndex + 1);
		if (A->Notifies.Num() > 0) Need = FMath::Max(Need, 1);
		if (A->AnimNotifyTracks.Num() >= Need) continue;
		while (A->AnimNotifyTracks.Num() < Need) A->AnimNotifyTracks.Add(FAnimNotifyTrack(*FString::FromInt(A->AnimNotifyTracks.Num() + 1), FLinearColor::White));
		for (FAnimNotifyTrack& T : A->AnimNotifyTracks) T.Notifies.Empty();
		for (FAnimNotifyEvent& N : A->Notifies) A->AnimNotifyTracks[FMath::Clamp(N.TrackIndex, 0, Need - 1)].Notifies.Add(&N);
		if (UAnimSequence* S = Cast<UAnimSequence>(A)) if (S->CompressionScheme && S->CompressionScheme->GetOutermost() == GetTransientPackage()) S->CompressionScheme = DuplicateObject(S->CompressionScheme, S);
		if (SaveUncooked(A)) ++Fixed;
		if ((Fixed % 40) == 0) CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
	ULog(FString::Printf(TEXT("notify tracks rebuilt in %d animations"), Fixed));
}

static void RunMapInfo()
{
	FString Map;
	FParse::Value(FCommandLine::Get(), TEXT("HNMap="), Map);
	UPackage* P = LoadPackage(nullptr, *Map, LOAD_None);
	UWorld* W = P ? UWorld::FindWorldInPackage(P) : nullptr;
	if (!W) { ULog(TEXT("no world")); return; }
	int32 Comps = 0, WithLM = 0, Lands = 0;
	TSet<UTexture2D*> Seen;
	for (TObjectIterator<ULandscapeComponent> It; It; ++It)
	{
		if (It->GetOutermost() != P) continue;
		++Lands;
		UTexture2D* H = It->HeightmapTexture;
		if (H && !Seen.Contains(H)) { Seen.Add(H); ULog(FString::Printf(TEXT("heightmap %s src %dx%d mips %d fmt %d lod %d srgb %d comp %d mipgen %d plat %d"), *H->GetName(), H->Source.GetSizeX(), H->Source.GetSizeY(), H->Source.GetNumMips(), (int32)H->Source.GetFormat(), (int32)H->LODGroup, H->SRGB ? 1 : 0, (int32)H->CompressionSettings, (int32)H->MipGenSettings, H->PlatformData ? H->PlatformData->Mips.Num() : -1)); }
		for (UTexture2D* Wm : It->WeightmapTextures) if (Wm && !Seen.Contains(Wm)) { Seen.Add(Wm); ULog(FString::Printf(TEXT("weightmap %s src %dx%d mips %d lod %d srgb %d comp %d"), *Wm->GetName(), Wm->Source.GetSizeX(), Wm->Source.GetSizeY(), Wm->Source.GetNumMips(), (int32)Wm->LODGroup, Wm->SRGB ? 1 : 0, (int32)Wm->CompressionSettings)); }
	}
	for (TObjectIterator<UStaticMeshComponent> It; It; ++It)
	{
		if (It->GetOutermost() != P) continue;
		++Comps;
		if (It->LODData.Num() > 0 && It->LODData[0].LightMap) ++WithLM;
	}
	int32 LMTex = 0, LMSrc = 0;
	for (TObjectIterator<ULightMapTexture2D> It; It; ++It) if (It->GetOutermost() == P) { ++LMTex; if (It->Source.GetSizeX() > 0) ++LMSrc; }
	ULog(FString::Printf(TEXT("landscape components %d, static mesh components %d (%d with lightmaps), lightmap textures %d (%d with source)"), Lands, Comps, WithLM, LMTex, LMSrc));
}

static void RunLandFix()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.umap"), true, false);
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		UPackage* P = LoadPackage(nullptr, *Pkg, LOAD_None);
		UWorld* W = P ? UWorld::FindWorldInPackage(P) : nullptr;
		if (!W || P->HasAnyPackageFlags(PKG_FilterEditorOnly)) continue;
		P->FullyLoad();
		int32 Fixed = 0;
		TArray<UObject*> Inner;
		GetObjectsWithOuter(P, Inner, true);
		for (UObject* O : Inner)
		{
			UTexture2D* T = Cast<UTexture2D>(O);
			if (!T || (T->LODGroup != TEXTUREGROUP_Terrain_Heightmap && T->LODGroup != TEXTUREGROUP_Terrain_Weightmap)) continue;
			T->CompressionNone = true;
			T->CompressionSettings = TC_Default;
			T->MipGenSettings = TMGS_LeaveExistingMips;
			T->SRGB = false;
			T->DeferCompression = false;
			++Fixed;
		}
		if (!Fixed) continue;
		ResetLoaders(P);
		const bool bOk = UPackage::SavePackage(P, W, RF_NoFlags, *F, GWarn, nullptr, false, true, SAVE_NoError);
		ULog(FString::Printf(TEXT("%s: %d landscape textures fixed, saved %d"), *Pkg, Fixed, bOk ? 1 : 0));
		CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
}

static void RunLandCollision()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.umap"), true, false);
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		UPackage* P = LoadPackage(nullptr, *Pkg, LOAD_None);
		UWorld* W = P ? UWorld::FindWorldInPackage(P) : nullptr;
		if (!W || P->HasAnyPackageFlags(PKG_FilterEditorOnly)) continue;
		P->FullyLoad();
		int32 Proxies = 0, Comps = 0;
		for (TObjectIterator<ALandscapeProxy> It; It; ++It)
		{
			if (It->GetOutermost() != P || It->IsPendingKill()) continue;
			It->RecreateCollisionComponents();
			for (ULandscapeComponent* C : It->LandscapeComponents) if (C) { C->UpdateCollisionLayerData(); ++Comps; }
			++Proxies;
		}
		if (!Proxies) continue;
		int32 WithHeights = 0;
		for (TObjectIterator<ULandscapeHeightfieldCollisionComponent> It; It; ++It)
			if (It->GetOutermost() == P && It->CollisionHeightData.GetBulkDataSize() > 0) ++WithHeights;
		ResetLoaders(P);
		const bool bOk = UPackage::SavePackage(P, W, RF_NoFlags, *F, GWarn, nullptr, false, true, SAVE_NoError);
		ULog(FString::Printf(TEXT("%s: %d landscapes, %d components, %d collision components with heights, saved %d"), *Pkg, Proxies, Comps, WithHeights, bOk ? 1 : 0));
		CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
}

static int32 PolysFromModel(UModel* M, ABrush* B)
{
	int32 N = 0;
	for (int32 i = 0; i < M->Nodes.Num(); ++i)
	{
		const FBspNode& Node = M->Nodes[i];
		if (Node.NumVertices < 3 || !M->Surfs.IsValidIndex(Node.iSurf)) continue;
		const FBspSurf& Surf = M->Surfs[Node.iSurf];
		FPoly Poly;
		Poly.Init();
		for (int32 v = 0; v < Node.NumVertices; ++v)
		{
			const int32 Vi = Node.iVertPool + v;
			if (!M->Verts.IsValidIndex(Vi) || !M->Points.IsValidIndex(M->Verts[Vi].pVertex)) { Poly.Vertices.Empty(); break; }
			Poly.Vertices.Add(M->Points[M->Verts[Vi].pVertex]);
		}
		if (Poly.Vertices.Num() < 3) continue;
		if (M->Vectors.IsValidIndex(Surf.vNormal)) Poly.Normal = M->Vectors[Surf.vNormal]; else Poly.CalcNormal();
		Poly.Base = M->Points.IsValidIndex(Surf.pBase) ? M->Points[Surf.pBase] : Poly.Vertices[0];
		if (M->Vectors.IsValidIndex(Surf.vTextureU)) Poly.TextureU = M->Vectors[Surf.vTextureU];
		if (M->Vectors.IsValidIndex(Surf.vTextureV)) Poly.TextureV = M->Vectors[Surf.vTextureV];
		Poly.Material = Surf.Material;
		Poly.PolyFlags = Surf.PolyFlags;
		Poly.Actor = B;
		Poly.iLink = M->Polys->Element.Num();
		M->Polys->Element.Add(Poly);
		++N;
	}
	return N;
}

static int32 PolysFromConvex(UModel* M, ABrush* B)
{
	UBrushComponent* BC = B->GetBrushComponent();
	UBodySetup* BS = BC ? BC->BrushBodySetup : nullptr;
	if (!BS) return 0;
	int32 N = 0;
	for (const FKConvexElem& E : BS->AggGeom.ConvexElems)
	{
		const TArray<FVector>& V = E.VertexData;
		if (V.Num() < 4) continue;
		FVector C(0);
		for (const FVector& P : V) C += P;
		C /= V.Num();
		TArray<FPlane> Planes;
		for (int32 a = 0; a < V.Num(); ++a)
		for (int32 b = a + 1; b < V.Num(); ++b)
		for (int32 c = b + 1; c < V.Num(); ++c)
		{
			FVector Nrm = (V[b] - V[a]) ^ (V[c] - V[a]);
			if (Nrm.SizeSquared() < 1e-6f) continue;
			Nrm.Normalize();
			if (((C - V[a]) | Nrm) > 0) Nrm = -Nrm;
			const FPlane Pl(V[a], Nrm);
			bool bOut = false;
			for (const FVector& P : V) if (Pl.PlaneDot(P) > 0.1f) { bOut = true; break; }
			if (bOut) continue;
			bool bDup = false;
			for (const FPlane& Q : Planes) if ((FVector(Q) | Nrm) > 0.999f && FMath::Abs(Q.W - Pl.W) < 0.1f) { bDup = true; break; }
			if (!bDup) Planes.Add(Pl);
		}
		for (const FPlane& Pl : Planes)
		{
			const FVector Nrm(Pl);
			TArray<FVector> On;
			for (const FVector& P : V) if (FMath::Abs(Pl.PlaneDot(P)) < 0.1f) On.AddUnique(P);
			if (On.Num() < 3) continue;
			FVector Ctr(0);
			for (const FVector& P : On) Ctr += P;
			Ctr /= On.Num();
			const FVector Ax = (On[0] - Ctr).GetSafeNormal();
			const FVector Ay = Nrm ^ Ax;
			On.Sort([&](const FVector& A, const FVector& Bv) { return FMath::Atan2((A - Ctr) | Ay, (A - Ctr) | Ax) < FMath::Atan2((Bv - Ctr) | Ay, (Bv - Ctr) | Ax); });
			FPoly Poly;
			Poly.Init();
			Poly.Vertices = On;
			Poly.CalcNormal();
			if ((Poly.Normal | Nrm) < 0)
			{
				TArray<FVector> Rev;
				for (int32 k = On.Num() - 1; k >= 0; --k) Rev.Add(On[k]);
				Poly.Vertices = Rev;
			}
			Poly.Normal = Nrm;
			Poly.Base = Poly.Vertices[0];
			FVector U, Vv;
			Nrm.FindBestAxisVectors(U, Vv);
			Poly.TextureU = U;
			Poly.TextureV = Vv;
			Poly.Actor = B;
			Poly.iLink = M->Polys->Element.Num();
			M->Polys->Element.Add(Poly);
			++N;
		}
	}
	return N;
}

static void RunBrushFix()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.umap"), true, false);
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UPackage* P = LoadPackage(nullptr, *Pkg, LOAD_None);
		UWorld* W = P ? UWorld::FindWorldInPackage(P) : nullptr;
		if (!W || P->HasAnyPackageFlags(PKG_FilterEditorOnly)) continue;
		P->FullyLoad();
		int32 Fixed = 0, FromNodes = 0, FromConvex = 0, Empty = 0, NoModel = 0;
		for (TObjectIterator<ABrush> It; It; ++It)
		{
			ABrush* B = *It;
			if (B->GetOutermost() != P || B->IsPendingKill() || B->HasAnyFlags(RF_ClassDefaultObject)) continue;
			if (!B->Brush)
			{
				B->Brush = NewObject<UModel>(B, NAME_None, RF_Transactional);
				B->Brush->Initialize(B, true);
				if (B->GetBrushComponent()) B->GetBrushComponent()->Brush = B->Brush;
				++NoModel;
			}
			UModel* M = B->Brush;
			if (M->Polys && M->Polys->Element.Num()) continue;
			if (!M->Polys) M->Polys = NewObject<UPolys>(M, NAME_None, RF_Transactional);
			M->Polys->Element.Empty();
			const int32 A = PolysFromModel(M, B);
			const int32 C = A ? 0 : PolysFromConvex(M, B);
			if (A) ++FromNodes; else if (C) ++FromConvex; else ++Empty;
			++Fixed;
		}
		if (!Fixed) { CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS); continue; }
		ResetLoaders(P);
		const bool bOk = UPackage::SavePackage(P, W, RF_NoFlags, *F, GWarn, nullptr, false, true, SAVE_NoError);
		ULog(FString::Printf(TEXT("%s: brushes %d from nodes %d from convex %d empty %d new models %d saved %d"), *Pkg, Fixed, FromNodes, FromConvex, Empty, NoModel, bOk ? 1 : 0));
		CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
}

static void RunAudit()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	int32 Loaded = 0, Bad = 0, Bps = 0, BpErr = 0;
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UPackage* P = LoadPackage(nullptr, *Pkg, LOAD_None);
		if (!P) { ++Bad; ULog(FString::Printf(TEXT("load failed %s"), *Pkg)); continue; }
		++Loaded;
		if (P->HasAnyPackageFlags(PKG_FilterEditorOnly)) ULog(FString::Printf(TEXT("cooked %s"), *Pkg));
		if ((Loaded % 200) == 0) CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
	for (TObjectIterator<UBlueprint> It; It; ++It)
	{
		UBlueprint* B = *It;
		if (B->HasAnyFlags(RF_ClassDefaultObject | RF_Transient) || !B->GetOutermost()->GetName().StartsWith(TEXT("/Game/"))) continue;
		++Bps;
		FKismetEditorUtilities::CompileBlueprint(B, false, true);
		if (B->Status == BS_Error) { ++BpErr; ULog(FString::Printf(TEXT("bp error %s"), *B->GetPathName())); }
	}
	ULog(FString::Printf(TEXT("audit loaded %d failed %d blueprints %d with errors %d"), Loaded, Bad, Bps, BpErr));
}

static void RunBodyInfo()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	int32 Total = 0, NoBody = 0, NoGeom = 0;
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UStaticMesh* SM = LoadObject<UStaticMesh>(nullptr, *(Pkg + TEXT(".") + FPackageName::GetShortName(Pkg)), nullptr, LOAD_NoWarn | LOAD_Quiet);
		if (!SM) continue;
		++Total;
		UBodySetup* BS = SM->BodySetup;
		if (!BS) { ++NoBody; ULog(FString::Printf(TEXT("nobody %s"), *Pkg)); continue; }
		const int32 Elems = BS->AggGeom.GetElementCount();
		int32 ConvexVerts = 0;
		for (const FKConvexElem& E : BS->AggGeom.ConvexElems) ConvexVerts += E.VertexData.Num();
		if (Elems == 0 || (BS->AggGeom.ConvexElems.Num() && ConvexVerts == 0)) { ++NoGeom; ULog(FString::Printf(TEXT("nogeom %s elems %d convex %d verts %d trace %d"), *Pkg, Elems, BS->AggGeom.ConvexElems.Num(), ConvexVerts, (int32)BS->CollisionTraceFlag)); }
		if ((Total % 300) == 0) CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	}
	ULog(FString::Printf(TEXT("meshes %d nobody %d nogeom %d"), Total, NoBody, NoGeom));
}

static void RunVerify()
{
	TArray<FString> Files;
	IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameContentDir(), TEXT("*.uasset"), true, false);
	for (const FString& F : Files)
	{
		FString Pkg;
		if (!FPackageName::TryConvertFilenameToLongPackageName(F, Pkg)) continue;
		if (!GUncookOnly.IsEmpty() && !Pkg.Contains(GUncookOnly)) continue;
		UObject* O = LoadObject<UObject>(nullptr, *(Pkg + TEXT(".") + FPackageName::GetShortName(Pkg)), nullptr, LOAD_NoWarn);
		if (!O) continue;
		const bool bCooked = O->GetOutermost()->HasAnyPackageFlags(PKG_FilterEditorOnly);
		if (UStaticMesh* SM = Cast<UStaticMesh>(O))
			ULog(FString::Printf(TEXT("mesh %s cooked %d sources %d lods %d verts %d tris %d"), *Pkg, bCooked, SM->SourceModels.Num(), SM->RenderData ? SM->RenderData->LODResources.Num() : -1, SM->RenderData && SM->RenderData->LODResources.Num() ? SM->RenderData->LODResources[0].GetNumVertices() : -1, SM->RenderData && SM->RenderData->LODResources.Num() ? SM->RenderData->LODResources[0].GetNumTriangles() : -1));
		else if (UTexture2D* T = Cast<UTexture2D>(O))
			ULog(FString::Printf(TEXT("texture %s cooked %d source %dx%d"), *Pkg, bCooked, T->Source.GetSizeX(), T->Source.GetSizeY()));
		else if (UAnimSequence* A = Cast<UAnimSequence>(O))
			ULog(FString::Printf(TEXT("anim %s cooked %d raw tracks %d frames %d"), *Pkg, bCooked, A->RawAnimationData.Num(), A->NumFrames));
		else if (USoundWave* W = Cast<USoundWave>(O))
			ULog(FString::Printf(TEXT("sound %s cooked %d raw %d bytes"), *Pkg, bCooked, W->RawData.GetBulkDataSize()));
		else if (UMaterial* M = Cast<UMaterial>(O))
			ULog(FString::Printf(TEXT("material %s cooked %d nodes %d basecolor %d"), *Pkg, bCooked, M->Expressions.Num(), M->BaseColor.Expression ? 1 : 0));
		else ULog(FString::Printf(TEXT("%s %s cooked %d"), *O->GetClass()->GetName(), *Pkg, bCooked));
	}
}

static bool HNUncookTick(float)
{
	if (!GEditor) return true;
	static bool bDone = false;
	if (bDone) return false;
	bDone = true;
	if (GUncookMode.Contains(TEXT("tex")) || GUncookMode == TEXT("all")) RunTextures();
	if (GUncookMode.Contains(TEXT("mat")) || GUncookMode == TEXT("all")) RunMaterials();
	if (GUncookMode.Contains(TEXT("rest")) || GUncookMode == TEXT("all")) RunRest();
	if (GUncookMode.Contains(TEXT("fixsrc"))) RunFixSources();
	if (GUncookMode.Contains(TEXT("maps"))) RunMaps();
	if (GUncookMode.Contains(TEXT("notify"))) RunNotifyTracks();
	if (GUncookMode.Contains(TEXT("mapinfo"))) RunMapInfo();
	if (GUncookMode.Contains(TEXT("landfix"))) RunLandFix();
	if (GUncookMode.Contains(TEXT("landcol"))) RunLandCollision();
	if (GUncookMode.Contains(TEXT("brushfix"))) RunBrushFix();
	if (GUncookMode.Contains(TEXT("audit"))) RunAudit();
	if (GUncookMode.Contains(TEXT("bodyinfo"))) RunBodyInfo();
	if (GUncookMode.Contains(TEXT("patch"))) RunPatch();
	if (GUncookMode.Contains(TEXT("matcheck"))) RunMatCheck();
	if (GUncookMode.Contains(TEXT("funcdump"))) { FString L; if (FParse::Value(FCommandLine::Get(), TEXT("HNFuncs="), L)) { TArray<FString> A; L.ParseIntoArray(A, TEXT(","), true); for (const FString& X : A) DumpFunction(X); } }
	if (GUncookMode.Contains(TEXT("matdump"))) RunMatDump();
	if (GUncookMode.Contains(TEXT("verify"))) RunVerify();
	FFileHelper::SaveStringToFile(FString::Join(GUncookLog, LINE_TERMINATOR), *(FPaths::GameSavedDir() / TEXT("uncook.log")));
	FPlatformMisc::RequestExit(false);
	return false;
}

void HNUncookStart()
{
	if (!FParse::Value(FCommandLine::Get(), TEXT("HNUncook="), GUncookMode)) return;
	GUncookMode = GUncookMode.ToLower();
	FParse::Value(FCommandLine::Get(), TEXT("HNUncookRoot="), GUncookRoot);
	FParse::Value(FCommandLine::Get(), TEXT("HNUncookOnly="), GUncookOnly);
	if (GUncookRoot.IsEmpty()) GUncookRoot = TEXT("C:/Users/nicdo/hn_work/a2_umodel");
	FTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&HNUncookTick), 3.0f);
}
#endif
