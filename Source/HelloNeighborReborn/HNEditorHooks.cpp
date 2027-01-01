#include "HelloNeighborReborn.h"
#include "HNTypes.h"
#include "ModuleManager.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"

#if WITH_EDITOR
#include "AllowWindowsPlatformTypes.h"
#include <Windows.h>
#include <DbgHelp.h>
#pragma comment(lib, "dbghelp.lib")
#include "HideWindowsPlatformTypes.h"

static bool ResolveExport(void* Addr, char* Out, size_t OutSize, char* ModName, size_t ModNameSize, unsigned long long* ModOff)
{
	HMODULE M = NULL; if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)Addr, &M) || !M) return false;
	char Path[260]; GetModuleFileNameA(M, Path, 260); const char* Slash = strrchr(Path, '\\'); strncpy_s(ModName, ModNameSize, Slash ? Slash + 1 : Path, _TRUNCATE);
	unsigned long Rva = (unsigned long)((char*)Addr - (char*)M); *ModOff = Rva;
	auto Dos = (PIMAGE_DOS_HEADER)M; auto Nt = (PIMAGE_NT_HEADERS)((char*)M + Dos->e_lfanew);
	auto& Dir = Nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT]; if (!Dir.VirtualAddress) return false;
	auto Exp = (PIMAGE_EXPORT_DIRECTORY)((char*)M + Dir.VirtualAddress);
	auto Funcs = (unsigned long*)((char*)M + Exp->AddressOfFunctions); auto Names = (unsigned long*)((char*)M + Exp->AddressOfNames); auto Ords = (unsigned short*)((char*)M + Exp->AddressOfNameOrdinals);
	unsigned long BestRva = 0; unsigned long BestName = 0;
	for (unsigned long i = 0; i < Exp->NumberOfNames; i++) { unsigned long FR = Funcs[Ords[i]]; if (FR <= Rva && FR > BestRva && (FR < Dir.VirtualAddress || FR >= Dir.VirtualAddress + Dir.Size)) { BestRva = FR; BestName = Names[i]; } }
	if (!BestName) return false;
	char Und[400]; if (!UnDecorateSymbolName((char*)M + BestName, Und, 400, UNDNAME_NO_ACCESS_SPECIFIERS | UNDNAME_NO_MEMBER_TYPE | UNDNAME_NO_ALLOCATION_MODEL)) strncpy_s(Und, (char*)M + BestName, _TRUNCATE);
	_snprintf_s(Out, OutSize, _TRUNCATE, "%s+0x%x", Und, (unsigned)(Rva - BestRva)); return true;
}

static LONG WINAPI HNVectoredHandler(PEXCEPTION_POINTERS Ex)
{
	if (Ex->ExceptionRecord->ExceptionCode != 1 && Ex->ExceptionRecord->ExceptionCode != 0xC0000005) return EXCEPTION_CONTINUE_SEARCH;
	static bool bBusy = false; if (bBusy) return EXCEPTION_CONTINUE_SEARCH; bBusy = true;
	FILE* F = fopen("ed_crash.txt", "a");
	if (F)
	{
		fprintf(F, "=== exception %x ===\n", (unsigned)Ex->ExceptionRecord->ExceptionCode);
		void* Stack[64]; unsigned short N = RtlCaptureStackBackTrace(0, 64, Stack, NULL);
		for (unsigned short i = 0; i < N; i++)
		{
			char Sym[500] = "?"; char Mod[100] = "?"; unsigned long long Off = 0; ResolveExport(Stack[i], Sym, 500, Mod, 100, &Off);
			fprintf(F, "%2d %s  [%s +0x%llx]\n", i, Sym, Mod, Off);
		}
		fclose(F);
	}
	if (Ex->ExceptionRecord->ExceptionCode == 0xC0000005 && IsInGameThread())
	{
		FILE* F2 = fopen("ed_crash.txt", "a"); if (F2) { fprintf(F2, "-- components registered without render state:\n"); int n = 0;
			for (TObjectIterator<UActorComponent> It; It && n < 30; ++It) { UActorComponent* C = *It; if (C->IsRegistered() && C->IsRenderStateCreated() && Cast<UPrimitiveComponent>(C) && !Cast<UPrimitiveComponent>(C)->SceneProxy && !C->HasAnyFlags(RF_ClassDefaultObject) && !C->IsTemplate()) { UStaticMeshComponent* SM = Cast<UStaticMeshComponent>(C); fprintf(F2, "  %s class=%s mesh=%s\n", TCHAR_TO_ANSI(*C->GetPathName()), TCHAR_TO_ANSI(*C->GetClass()->GetName()), SM && SM->StaticMesh ? TCHAR_TO_ANSI(*SM->StaticMesh->GetPathName()) : "-"); n++; } }
			fclose(F2); }
	}
	bBusy = false;
	return EXCEPTION_CONTINUE_SEARCH;
}

static bool HookExport(const char* Dll, const char* Mangled, void* Detour)
{
	HMODULE M = GetModuleHandleA(Dll); if (!M) return false;
	void* A = (void*)GetProcAddress(M, Mangled); if (!A) return false;
	unsigned long Old; if (!VirtualProtect(A, 16, PAGE_EXECUTE_READWRITE, &Old)) return false;
	unsigned char Patch[14] = { 0xFF, 0x25, 0, 0, 0, 0 }; *(void**)(Patch + 6) = Detour; memcpy(A, Patch, 14);
	VirtualProtect(A, 16, Old, &Old); FlushInstructionCache(GetCurrentProcess(), A, 16); return true;
}

#include "MaterialExpressionIO.h"
#include "Materials/Material.h"
#include "Materials/MaterialFunction.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Engine/Texture2D.h"
#include "Engine/TextureCube.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Sound/SoundWave.h"
#include "Materials/MaterialExpression.h"
#include "UObject/CoreObjectVersion.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundNodeWavePlayer.h"
#include "Sound/SoundNode.h"
#include "Engine/Brush.h"
#include "Engine/Polys.h"
#include "Model.h"
#include "Components/BrushComponent.h"

static bool CookedSerExpr(FArchive& Ar, FExpressionInput& I)
{
	Ar.UsingCustomVersion(FCoreObjectVersion::GUID);
	if (Ar.CustomVer(FCoreObjectVersion::GUID) < FCoreObjectVersion::MaterialInputNativeSerialize) return false;
	const bool bCookedLoad = Ar.IsLoading() && Ar.IsFilterEditorOnly();
	{ static int N = 0; if (N++ < 40) { FILE* F = fopen("hook.log", "a"); if (F) { fprintf(F, "SerExpr loading=%d filterEO=%d cooking=%d tell=%lld\n", (int)Ar.IsLoading(), (int)Ar.IsFilterEditorOnly(), (int)Ar.IsCooking(), (long long)Ar.Tell()); fclose(F); } } }
	if (!bCookedLoad && !Ar.IsCooking()) { Ar << I.Expression; }
	Ar << I.OutputIndex; Ar << I.InputName; Ar << I.Mask; Ar << I.MaskR; Ar << I.MaskG; Ar << I.MaskB; Ar << I.MaskA;
	if (bCookedLoad) { Ar << I.ExpressionName; }
	else if (Ar.IsSaving() && Ar.IsCooking()) { I.ExpressionName = I.Expression ? I.Expression->GetFName() : NAME_None; Ar << I.ExpressionName; }
	return true;
}
template <class T> static bool CookedSerMat(FArchive& Ar, FMaterialInput<T>& I)
{
	if (!CookedSerExpr(Ar, I)) return false;
	bool b = I.UseConstant; Ar << b; I.UseConstant = b; Ar << I.Constant; return true;
}
static bool H_SerExpr(FExpressionInput* T, FArchive& Ar) { return CookedSerExpr(Ar, *T); }
static bool H_SerColor(FColorMaterialInput* T, FArchive& Ar) { return CookedSerMat<FColor>(Ar, *T); }
static bool H_SerScalar(FScalarMaterialInput* T, FArchive& Ar) { return CookedSerMat<float>(Ar, *T); }
static bool H_SerVector(FVectorMaterialInput* T, FArchive& Ar) { return CookedSerMat<FVector>(Ar, *T); }
static bool H_SerVector2(FVector2MaterialInput* T, FArchive& Ar) { return CookedSerMat<FVector2D>(Ar, *T); }
static bool H_SerAttr(FMaterialAttributesInput* T, FArchive& Ar) { return CookedSerExpr(Ar, *T); }

static bool IsExprInputStructName(const FName& N)
{
	static const FName Names[] = { FName(TEXT("ExpressionInput")), FName(TEXT("ColorMaterialInput")), FName(TEXT("ScalarMaterialInput")), FName(TEXT("VectorMaterialInput")), FName(TEXT("Vector2MaterialInput")), FName(TEXT("MaterialAttributesInput")) };
	for (const FName& X : Names) if (X == N) return true; return false;
}
static int GRelinkResolved=0, GRelinkAlready=0, GRelinkMissing=0;
static void RelinkStruct(UStruct* S, uint8* Data, UObject* Outer, int Depth)
{
	if (Depth > 4 || !S || !Data) return;
	for (TFieldIterator<UProperty> It(S); It; ++It)
	{
		UProperty* P = *It;
		if (UStructProperty* SP = Cast<UStructProperty>(P))
		{
			for (int32 i = 0; i < SP->ArrayDim; i++)
			{
				uint8* Ptr = SP->ContainerPtrToValuePtr<uint8>(Data, i);
				if (IsExprInputStructName(SP->Struct->GetFName()))
				{
					FExpressionInput* In = (FExpressionInput*)Ptr;
					if (In->Expression) GRelinkAlready++; else if (In->ExpressionName != NAME_None) { In->Expression = FindObjectFast<UMaterialExpression>(Outer, In->ExpressionName, false, false); if (In->Expression) GRelinkResolved++; else GRelinkMissing++; }
				}
				else RelinkStruct(SP->Struct, Ptr, Outer, Depth + 1);
			}
		}
		else if (UArrayProperty* AP = Cast<UArrayProperty>(P))
		{
			if (UStructProperty* IS = Cast<UStructProperty>(AP->Inner))
			{
				FScriptArrayHelper H(AP, AP->ContainerPtrToValuePtr<void>(Data));
				for (int32 k = 0; k < H.Num(); k++)
				{
					uint8* Ptr = H.GetRawPtr(k);
					if (IsExprInputStructName(IS->Struct->GetFName())) { FExpressionInput* In = (FExpressionInput*)Ptr; if (!In->Expression && In->ExpressionName != NAME_None) In->Expression = FindObjectFast<UMaterialExpression>(Outer, In->ExpressionName, false, false); }
					else RelinkStruct(IS->Struct, Ptr, Outer, Depth + 1);
				}
			}
		}
	}
}
static void RelinkMaterialGraph(UObject* Owner)
{
	RelinkStruct(Owner->GetClass(), (uint8*)Owner, Owner, 0);
	TArray<UObject*> Subs; GetObjectsWithOuter(Owner, Subs, false);
	for (UObject* O : Subs) if (UMaterialExpression* E = Cast<UMaterialExpression>(O)) { RelinkStruct(E->GetClass(), (uint8*)E, Owner, 0); E->Material = Cast<UMaterial>(Owner); }
}

typedef void (*PostLoadFn)(UObject*);
static PostLoadFn GOrigMatPostLoad = nullptr; static PostLoadFn GOrigFuncPostLoad = nullptr;
static void H_MatPostLoad(UObject* Self) { GRelinkResolved=GRelinkAlready=GRelinkMissing=0; RelinkMaterialGraph(Self); if (UMaterial* M0 = Cast<UMaterial>(Self)) { M0->Expressions.Remove(nullptr); } { FILE* F = fopen("relink.log", "a"); if (F) { fprintf(F, "%s resolved=%d already=%d missing=%d\n", TCHAR_TO_ANSI(*Self->GetPathName()), GRelinkResolved, GRelinkAlready, GRelinkMissing); fclose(F); } } GOrigMatPostLoad(Self); { UMaterial* Mat = Cast<UMaterial>(Self); FILE* F = fopen("sm.log", "a"); if (F && Mat) { FMaterialResource* R = Mat->GetMaterialResource(GMaxRHIFeatureLevel); FMaterialShaderMap* SM = R ? R->GetGameThreadShaderMap() : nullptr; fprintf(F, "%s res=%p sm=%p rhiPlat=%d feat=%d\n", TCHAR_TO_ANSI(*Self->GetPathName()), R, SM, (int)GMaxRHIShaderPlatform, (int)GMaxRHIFeatureLevel); if (SM) fprintf(F, "   map platform=%d complete=?\n", (int)SM->GetShaderPlatform()); } if (F) fclose(F); } }
static void H_FuncPostLoad(UObject* Self) { RelinkMaterialGraph(Self); GOrigFuncPostLoad(Self); }

static bool PatchVTable(UClass* Cls, const char* Dll, const char* MangledPostLoad, void* Hook, PostLoadFn* OutOrig)
{
	HMODULE M = GetModuleHandleA(Dll); void* Target = M ? (void*)GetProcAddress(M, MangledPostLoad) : nullptr; if (!Target) return false;
	void** VT = *(void***)Cls->GetDefaultObject();
	for (int i = 0; i < 600; i++)
	{
		if (VT[i] == Target)
		{
			unsigned long Old; VirtualProtect(&VT[i], 8, PAGE_EXECUTE_READWRITE, &Old); *OutOrig = (PostLoadFn)VT[i]; VT[i] = Hook; VirtualProtect(&VT[i], 8, Old, &Old); return true;
		}
	}
	return false;
}

typedef bool (*CachedFn)(UObject*, const void*);
static CachedFn GOrigMatCached = nullptr; static CachedFn GOrigMiCached = nullptr;
static TMap<const UObject*, double> GCookCacheWaits;
static bool CookCachedGiveUp(UObject* Self, bool bCached)
{
	if (bCached) return true;
	const double Now = FPlatformTime::Seconds();
	double& Since = GCookCacheWaits.FindOrAdd(Self);
	if (Since == 0.0) Since = Now;
	if (Now - Since < 120.0) return false;
	if (Since > 0.0)
	{
		Since = -1.0;
	}
	return true;
}
static bool H_MatCached(UObject* Self, const void* Platform) { return CookCachedGiveUp(Self, GOrigMatCached(Self, Platform)); }
static bool H_MiCached(UObject* Self, const void* Platform) { return CookCachedGiveUp(Self, GOrigMiCached(Self, Platform)); }
static CachedFn GOrigWaveCached = nullptr; static CachedFn GOrigBpCached = nullptr;
static bool H_WaveCached(UObject* Self, const void* Platform) { return CookCachedGiveUp(Self, GOrigWaveCached(Self, Platform)); }
static bool H_BpCached(UObject* Self, const void* Platform) { return CookCachedGiveUp(Self, GOrigBpCached(Self, Platform)); }

static bool H_OpsExpr(void*, FArchive& Ar, void* D) { return CookedSerExpr(Ar, *(FExpressionInput*)D); }
static bool H_OpsColor(void*, FArchive& Ar, void* D) { return CookedSerMat<FColor>(Ar, *(FColorMaterialInput*)D); }
static bool H_OpsScalar(void*, FArchive& Ar, void* D) { return CookedSerMat<float>(Ar, *(FScalarMaterialInput*)D); }
static bool H_OpsVector(void*, FArchive& Ar, void* D) { return CookedSerMat<FVector>(Ar, *(FVectorMaterialInput*)D); }
static bool H_OpsVector2(void*, FArchive& Ar, void* D) { return CookedSerMat<FVector2D>(Ar, *(FVector2MaterialInput*)D); }
static bool H_OpsAttr(void*, FArchive& Ar, void* D) { return CookedSerExpr(Ar, *(FMaterialAttributesInput*)D); }
static bool PatchStructOps(const TCHAR* StructName, void* Hook)
{
	UScriptStruct* S = FindObject<UScriptStruct>(ANY_PACKAGE, StructName); if (!S) return false;
	void* Ops = S->GetCppStructOps(); if (!Ops) return false;
	void** VT = *(void***)Ops; unsigned long Old; VirtualProtect(&VT[7], 8, PAGE_EXECUTE_READWRITE, &Old); VT[7] = Hook; VirtualProtect(&VT[7], 8, Old, &Old); return true;
}
static void* H_NullProxy(void*) { return nullptr; }
static bool PatchBrushProxy()
{
	HMODULE M = GetModuleHandleA("UE4Editor-Engine.dll"); void* Base = M ? (void*)GetProcAddress(M, "?CreateSceneProxy@UPrimitiveComponent@@UEAAPEAVFPrimitiveSceneProxy@@XZ") : nullptr; if (!Base) return false;
	void** VT = *(void***)UPrimitiveComponent::StaticClass()->GetDefaultObject();
	for (int i = 0; i < 600; i++) if (VT[i] == Base)
	{
		void** BV = *(void***)UBrushComponent::StaticClass()->GetDefaultObject(); unsigned long Old; VirtualProtect(&BV[i], 8, PAGE_EXECUTE_READWRITE, &Old); BV[i] = (void*)&H_NullProxy; VirtualProtect(&BV[i], 8, Old, &Old); return true;
	}
	return false;
}
static bool H_CookFalse(void*, const FName&, bool, bool, void*, void*) { return false; }
static bool PatchLandscapeCollision()
{
	FModuleManager::Get().LoadModule(TEXT("Landscape"));
	HMODULE M = GetModuleHandleA("UE4Editor-Landscape.dll"); void* Rc = M ? (void*)GetProcAddress(M, "?RecreateCollision@ULandscapeHeightfieldCollisionComponent@@UEAAXXZ") : nullptr; if (!Rc) return false;
	UClass* C = FindObject<UClass>(ANY_PACKAGE, TEXT("LandscapeHeightfieldCollisionComponent")); if (!C) return false;
	void** VT = *(void***)C->GetDefaultObject();
	for (int i = 2; i < 700; i++) if (VT[i] == Rc) { unsigned long Old; VirtualProtect(&VT[i - 2], 8, PAGE_EXECUTE_READWRITE, &Old); VT[i - 2] = (void*)&H_CookFalse; VirtualProtect(&VT[i - 2], 8, Old, &Old); return true; }
	return false;
}
static void H_Nop(void*) {}
static bool H_RetTrue4(void*, const TCHAR*, void*, void*) { return true; }

static void* FindFuncByWideString(HMODULE M, const wchar_t* S)
{
	auto Dos = (PIMAGE_DOS_HEADER)M; auto Nt = (PIMAGE_NT_HEADERS)((char*)M + Dos->e_lfanew); auto Sec = IMAGE_FIRST_SECTION(Nt);
	size_t Len = wcslen(S) * 2; char* StrAddr = nullptr;
	for (int i = 0; i < Nt->FileHeader.NumberOfSections && !StrAddr; i++)
	{
		if (Sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) continue;
		char* B = (char*)M + Sec[i].VirtualAddress; size_t Sz = Sec[i].Misc.VirtualSize;
		for (size_t o = 0; o + Len <= Sz; o += 2) if (memcmp(B + o, S, Len) == 0) { StrAddr = B + o; break; }
	}
	if (!StrAddr) return nullptr;
	for (int i = 0; i < Nt->FileHeader.NumberOfSections; i++)
	{
		if (!(Sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
		unsigned char* B = (unsigned char*)M + Sec[i].VirtualAddress; size_t Sz = Sec[i].Misc.VirtualSize;
		for (size_t o = 0; o + 7 <= Sz; o++)
		{
			if ((B[o] == 0x48 || B[o] == 0x4C) && B[o + 1] == 0x8D && (B[o + 2] & 0xC7) == 0x05)
			{
				int Disp = *(int*)(B + o + 3); char* Target = (char*)(B + o + 7) + Disp;
				if (Target == StrAddr)
				{
					unsigned long long Base = 0; auto RF = RtlLookupFunctionEntry((unsigned long long)(B + o), &Base, nullptr);
					if (RF) return (void*)(Base + RF->BeginAddress);
				}
			}
		}
	}
	return nullptr;
}
static bool HookAddr(void* A, void* Detour)
{
	unsigned long Old; if (!A || !VirtualProtect(A, 16, PAGE_EXECUTE_READWRITE, &Old)) return false;
	unsigned char Patch[14] = { 0xFF, 0x25, 0, 0, 0, 0 }; *(void**)(Patch + 6) = Detour; memcpy(A, Patch, 14);
	VirtualProtect(A, 16, Old, &Old); FlushInstructionCache(GetCurrentProcess(), A, 16); return true;
}
static bool H_RetTrueAny(void*, void*, bool) { return true; }
static bool PatchShaderMapIsComplete()
{
	HMODULE M = GetModuleHandleA("UE4Editor-Engine.dll"); if (!M) return false;
	void* F = FindFuncByWideString(M, L"Incomplete material %s, missing Vertex Factory %s.");
	return HookAddr(F, (void*)&H_RetTrueAny);
}
static int HN_IsStructureValid(const UScriptStruct*, const UStruct*, FString*) { return 0;  }
static bool HN_Fill_MakeStructureDefaultValue(const UUserDefinedStruct* Struct, uint8* Data) { if (Struct && Data) { const_cast<UUserDefinedStruct*>(Struct)->InitializeStruct(Data); } return true; }

static bool H_GenHierarchy(const UClass* InClass, TArray<const UBlueprintGeneratedClass*>& Out)
{
	Out.Empty();
	bool bNoErrors = true;
	while (const UBlueprintGeneratedClass* BPGClass = Cast<const UBlueprintGeneratedClass>(InClass))
	{
		const UBlueprint* BP = Cast<const UBlueprint>(BPGClass->ClassGeneratedBy);
		bNoErrors &= (BP == nullptr) || (BP->Status != BS_Error);
		Out.Add(BPGClass);
		InClass = BPGClass->GetSuperClass();
	}
	return bNoErrors;
}

static void InstallEditorHooks()
{
	FModuleManager::Get().LoadModule(TEXT("UnrealEd"));
	const char* Ed = "UE4Editor-UnrealEd.dll";
	bool a = HookExport(Ed, "?IsStructureValid@FStructureEditorUtils@@SA?AW4EStructureError@1@PEBVUScriptStruct@@PEBVUStruct@@PEAVFString@@@Z", (void*)&HN_IsStructureValid);
	bool b = HookExport(Ed, "?Fill_MakeStructureDefaultValue@FStructureEditorUtils@@SA_NPEBVUUserDefinedStruct@@PEAE@Z", (void*)&HN_Fill_MakeStructureDefaultValue);
	const char* En = "UE4Editor-Engine.dll"; int ok = 0;
	ok += HookExport(En, "?Serialize@FExpressionInput@@QEAA_NAEAVFArchive@@@Z", (void*)&H_SerExpr);
	ok += HookExport(En, "?Serialize@FColorMaterialInput@@QEAA_NAEAVFArchive@@@Z", (void*)&H_SerColor);
	ok += HookExport(En, "?Serialize@FScalarMaterialInput@@QEAA_NAEAVFArchive@@@Z", (void*)&H_SerScalar);
	ok += HookExport(En, "?Serialize@FVectorMaterialInput@@QEAA_NAEAVFArchive@@@Z", (void*)&H_SerVector);
	ok += HookExport(En, "?Serialize@FVector2MaterialInput@@QEAA_NAEAVFArchive@@@Z", (void*)&H_SerVector2);
	ok += HookExport(En, "?Serialize@FMaterialAttributesInput@@QEAA_NAEAVFArchive@@@Z", (void*)&H_SerAttr);
	bool vm = PatchVTable(UMaterial::StaticClass(), En, "?PostLoad@UMaterial@@UEAAXXZ", (void*)&H_MatPostLoad, &GOrigMatPostLoad);
	bool vf = PatchVTable(UMaterialFunction::StaticClass(), En, "?PostLoad@UMaterialFunction@@UEAAXXZ", (void*)&H_FuncPostLoad, &GOrigFuncPostLoad);
	int so = 0; so += PatchStructOps(TEXT("ExpressionInput"), (void*)&H_OpsExpr); so += PatchStructOps(TEXT("ColorMaterialInput"), (void*)&H_OpsColor); so += PatchStructOps(TEXT("ScalarMaterialInput"), (void*)&H_OpsScalar); so += PatchStructOps(TEXT("VectorMaterialInput"), (void*)&H_OpsVector); so += PatchStructOps(TEXT("Vector2MaterialInput"), (void*)&H_OpsVector2); so += PatchStructOps(TEXT("MaterialAttributesInput"), (void*)&H_OpsAttr);
	UE_LOG(LogTemp, Warning, TEXT("GenHierarchy hook=%d"), (int)HookExport(En, "?GetGeneratedClassesHierarchy@UBlueprintGeneratedClass@@SA_NPEBVUClass@@AEAV?$TArray@PEBVUBlueprintGeneratedClass@@VFDefaultAllocator@@@@@Z", (void*)&H_GenHierarchy));
	const bool bCooking = FString(FCommandLine::Get()).Contains(TEXT("-run=cook"));
	if (bCooking)
	{
		const bool mc = PatchVTable(UMaterial::StaticClass(), En, "?IsCachedCookedPlatformDataLoaded@UMaterial@@UEAA_NPEBVITargetPlatform@@@Z", (void*)&H_MatCached, (PostLoadFn*)&GOrigMatCached);
		const bool ic = PatchVTable(UMaterialInstanceConstant::StaticClass(), En, "?IsCachedCookedPlatformDataLoaded@UMaterialInstance@@UEAA_NPEBVITargetPlatform@@@Z", (void*)&H_MiCached, (PostLoadFn*)&GOrigMiCached);
		UE_LOG(LogTemp, Warning, TEXT("material cache give-up patched material=%d instance=%d"), (int)mc, (int)ic);
		const int tx = 0;
		const bool wv = PatchVTable(USoundWave::StaticClass(), En, "?IsCachedCookedPlatformDataLoaded@USoundWave@@UEAA_NPEBVITargetPlatform@@@Z", (void*)&H_WaveCached, (PostLoadFn*)&GOrigWaveCached);
		const bool bp = PatchVTable(UBlueprint::StaticClass(), En, "?IsCachedCookedPlatformDataLoaded@UBlueprint@@UEAA_NPEBVITargetPlatform@@@Z", (void*)&H_BpCached, (PostLoadFn*)&GOrigBpCached);
		UE_LOG(LogTemp, Warning, TEXT("cache give-up patched textures=%d/3 soundwave=%d blueprint=%d"), tx, (int)wv, (int)bp);
	}
	UE_LOG(LogTemp, Warning, TEXT("shadermap IsComplete patched=%d%s"), 0, bCooking ? TEXT(" (skipped: cooking)") : TEXT(""));
	UE_LOG(LogTemp, Warning, TEXT("landscape editordata hook=%d"), (int)HookExport("UE4Editor-UnrealEd.dll", "?HandleUpdateLandscapeEditorDataCommand@UUnrealEdEngine@@QEAA_NPEB_WAEAVFOutputDevice@@PEAVUWorld@@@Z", (void*)&H_RetTrue4));
	UE_LOG(LogTemp, Warning, TEXT("landscape addcoll hook=%d"), (int)HookExport("UE4Editor-Landscape.dll", "?UpdateAllAddCollisions@ULandscapeInfo@@QEAAXXZ", (void*)&H_Nop));
	UE_LOG(LogTemp, Warning, TEXT("landscape collision patched=%d"), 0);
	UE_LOG(LogTemp, Warning, TEXT("brush proxy patched=%d"), (int)PatchBrushProxy());
	UE_LOG(LogTemp, Warning, TEXT("structops patched=%d/6"), so);
	UE_LOG(LogTemp, Warning, TEXT("material hooks: serializers=%d/6 matPostLoad=%d funcPostLoad=%d"), ok, vm, vf);
	UE_LOG(LogTemp, Warning, TEXT("editor hooks installed: IsStructureValid=%d Fill_MakeStructureDefaultValue=%d"), a, b);
}
#endif

#if WITH_EDITOR
static bool DumpVTables(float)
{
	static bool bDone = false; if (bDone) return false; if (!GEngine) return true; bDone = true;
	const char* Dlls[] = { "UE4Editor-Engine.dll", "UE4Editor-CoreUObject.dll", "UE4Editor-AIModule.dll", "UE4Editor-UMG.dll", "UE4Editor-Slate.dll" };
	TMap<void*, FString> Exports;
	for (const char* D : Dlls)
	{
		HMODULE M = GetModuleHandleA(D); if (!M) continue;
		auto Dos = (PIMAGE_DOS_HEADER)M; auto Nt = (PIMAGE_NT_HEADERS)((char*)M + Dos->e_lfanew); auto& Dir = Nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT]; if (!Dir.VirtualAddress) continue;
		auto Exp = (PIMAGE_EXPORT_DIRECTORY)((char*)M + Dir.VirtualAddress); auto Funcs = (unsigned long*)((char*)M + Exp->AddressOfFunctions); auto Names = (unsigned long*)((char*)M + Exp->AddressOfNames); auto Ords = (unsigned short*)((char*)M + Exp->AddressOfNameOrdinals);
		for (unsigned long i = 0; i < Exp->NumberOfNames; i++) { char Und[600]; const char* Mang = (const char*)M + Names[i]; if (!UnDecorateSymbolName(Mang, Und, 600, UNDNAME_NO_ACCESS_SPECIFIERS | UNDNAME_NO_MEMBER_TYPE | UNDNAME_NO_ALLOCATION_MODEL | UNDNAME_NO_ALLOCATION_LANGUAGE | UNDNAME_NO_THISTYPE | UNDNAME_NO_RETURN_UDT_MODEL)) strncpy_s(Und, Mang, _TRUNCATE); Exports.Add((char*)M + Funcs[Ords[i]], ANSI_TO_TCHAR(Und)); }
	}
	const TCHAR* Classes[] = { TEXT("Object"), TEXT("Actor"), TEXT("Pawn"), TEXT("Character"), TEXT("Controller"), TEXT("PlayerController"), TEXT("AIController"), TEXT("ActorComponent"), TEXT("SceneComponent"), TEXT("PrimitiveComponent"), TEXT("StaticMeshComponent"), TEXT("SkeletalMeshComponent"), TEXT("CharacterMovementComponent"), TEXT("MovementComponent"), TEXT("NavMovementComponent"), TEXT("PawnMovementComponent"), TEXT("HUD"), TEXT("UserWidget"), TEXT("PathFollowingComponent"), TEXT("GameMode"), TEXT("Info"), TEXT("SpotLightComponent"), TEXT("LightComponent"), TEXT("SpringArmComponent"), TEXT("CameraComponent"), TEXT("AudioComponent"), TEXT("RecastNavMesh"), TEXT("NavArea"), TEXT("AnimNotify"), TEXT("StaticMeshActor"), TEXT("Volume"), TEXT("SceneCaptureComponent2D"), TEXT("SceneCapture2D"), TEXT("CameraActor"), TEXT("SaveGame") };
	FILE* F = fopen("vt_editor.txt", "w");
	for (const TCHAR* CN : Classes)
	{
		UClass* C = FindObject<UClass>(ANY_PACKAGE, CN); if (!C) continue; UObject* CDO = C->GetDefaultObject(); if (!CDO) continue;
		void** VT = *(void***)CDO; fprintf(F, "CLASS %s\n", TCHAR_TO_ANSI(CN));
		for (int i = 0; i < 520; i++)
		{
			void* P = VT[i]; HMODULE Mod = NULL; if (!P || !GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)P, &Mod) || !Mod) break;
			FString* N = Exports.Find(P); fprintf(F, "%d\t%s\n", i, N ? TCHAR_TO_ANSI(**N) : "?");
		}
	}
	fclose(F); UE_LOG(LogTemp, Warning, TEXT("vtables dumped")); return false;
}
#endif
static TArray<float> GShotTimes; static float GShotClock = 0.f; static int32 GShotIdx = 0;
static bool HNShotTicker(float Dt)
{
	if (GShotIdx >= GShotTimes.Num()) return false;
	UWorld* W = GEngine && GEngine->GameViewport ? GEngine->GameViewport->GetWorld() : nullptr;
	if (!W) return true;
	GShotClock += Dt;
	if (GShotClock >= GShotTimes[GShotIdx]) { GEngine->Exec(W, TEXT("HighResShot 960x540")); GShotIdx++; }
	return true;
}
#if WITH_EDITOR
static void HNResolveNode(USoundNode* N, int32& Fixed, int32& Total)
{
	if (!N) return;
	if (USoundNodeWavePlayer* WP = Cast<USoundNodeWavePlayer>(N)) { Total++; if (!WP->GetSoundWave()) { WP->LoadAsset(true); if (WP->GetSoundWave()) Fixed++; } }
	for (USoundNode* C : N->ChildNodes) HNResolveNode(C, Fixed, Total);
}
static void HNResolveCues()
{
	static int32 LastCount = -1; int32 Cnt = 0; for (TObjectIterator<USoundCue> It; It; ++It) Cnt++;
	if (Cnt == LastCount) return; LastCount = Cnt;
	int32 Fixed = 0, Total = 0, Unresolved = 0;
	for (TObjectIterator<USoundCue> It; It; ++It) { const int32 Before = Fixed; HNResolveNode(It->FirstNode, Fixed, Total); }
	for (TObjectIterator<USoundCue> It; It; ++It) { int32 F = 0, T = 0; HNResolveNode(It->FirstNode, F, T); }
}
static bool HNRootClasses(float)
{
	HNResolveCues();
	static int Ticks = 0; if (++Ticks == 6 && GEngine) { static const TCHAR* Keys[] = { TEXT("/Game/BP_GameplayGameMode.BP_GameplayGameMode_C"), TEXT("/Game/Player/BP_Human.BP_Human_C"), TEXT("/Game/Sosed/BP_Sosed.BP_Sosed_C"), TEXT("/Game/BP_Music.BP_Music_C") }; for (const TCHAR* K : Keys) LoadObject<UClass>(nullptr, K); }
	for (TObjectIterator<UBlueprintGeneratedClass> It; It; ++It)
	{
		UBlueprintGeneratedClass* C = *It;
		if (C && !C->IsRooted() && !C->IsPendingKill() && C->GetOutermost() && C->GetOutermost()->GetName().StartsWith(TEXT("/Game/")) && !C->GetOutermost()->GetName().StartsWith(TEXT("/Game/Maps/")))
		{
			C->AddToRoot();
			if (UObject* CDO = C->GetDefaultObject(false)) if (!CDO->IsRooted()) CDO->AddToRoot();
		}
	}
	return true;
}
#endif
#if WITH_EDITOR
static void HNMakeResident(FUntypedBulkData& B)
{
	if (!B.IsBulkDataLoaded() && B.CanLoadFromDisk() && B.GetBulkDataSize() > 0) B.ForceBulkDataResident();
}
static void HNResidentAfterLoad()
{
	for (TObjectIterator<USoundWave> It; It; ++It)
	{
		HNMakeResident(It->RawData);
		if (It->CompressedFormatData.Contains(TEXT("OGG"))) HNMakeResident(It->CompressedFormatData.GetFormat(TEXT("OGG")));
	}
	for (TObjectIterator<UTexture2D> It; It; ++It)
	{
		if (!It->PlatformData) continue;
		for (FTexture2DMipMap& Mip : It->PlatformData->Mips) HNMakeResident(Mip.BulkData);
	}
}
#endif
#if WITH_EDITOR
void HNUncookStart();
#endif
#if WITH_EDITOR
static void HNBrushPolysAfterLoad()
{
	for (TObjectIterator<ABrush> It; It; ++It)
	{
		ABrush* B = *It;
		if (B->IsPendingKill() || B->HasAnyFlags(RF_ClassDefaultObject)) continue;
		if (!B->Brush)
		{
			B->Brush = NewObject<UModel>(B, NAME_None, RF_Transactional);
			B->Brush->Initialize(B, true);
			if (B->GetBrushComponent()) B->GetBrushComponent()->Brush = B->Brush;
		}
		if (!B->Brush->Polys) B->Brush->Polys = NewObject<UPolys>(B->Brush, NAME_None, RF_Transactional);
	}
}
static void HNBrushPolysWorldInit(UWorld*, const UWorld::InitializationValues)
{
	HNBrushPolysAfterLoad();
}
#endif

class FHNModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
#if WITH_EDITOR
		if (FParse::Param(FCommandLine::Get(), TEXT("HNVTables"))) FTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&DumpVTables), 8.f);
#endif
		{ FString S; if (FParse::Value(FCommandLine::Get(), TEXT("HNShots="), S)) { TArray<FString> P; S.ParseIntoArray(P, TEXT(","), true); for (auto& X : P) GShotTimes.Add(FCString::Atof(*X)); FTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&HNShotTicker)); } }
#if WITH_EDITOR
		if (!FParse::Param(FCommandLine::Get(), TEXT("HNNoHooks")))
		{
			FTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&HNRootClasses), 0.5f);
		}
		AddVectoredExceptionHandler(1, HNVectoredHandler);
		InstallEditorHooks();
		FCoreUObjectDelegates::PostLoadMap.AddStatic(&HNBrushPolysAfterLoad);
		FWorldDelegates::OnPostWorldInitialization.AddStatic(&HNBrushPolysWorldInit);
		FCoreUObjectDelegates::PostLoadMap.AddStatic(&HNResidentAfterLoad);
		HNUncookStart();
#endif
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FHNModule, HelloNeighborReborn, "HelloNeighborReborn");

