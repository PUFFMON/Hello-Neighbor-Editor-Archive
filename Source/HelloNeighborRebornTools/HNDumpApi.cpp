// Not part of the original game. -mode=dumpapi: the reflection of every native class, struct, enum and function known to
// the editor (engine, plugins, the game module), for ue4dec bp-graphs: it needs the purity, parameters and metadata of
// the functions the original bytecode calls and the members of the structs it builds.
//
//   CLASS   <path> <super path> <class flags>
//   PROP    <name> <type> <property flags>                  (members of the class or struct above)
//   STRUCT  <path> <super path> <meta: HasNativeMake=..|HasNativeBreak=..>
//   FUNC    <owner path> <name> <function flags> <meta k=v|k=v>
//   PARM    <name> <type> <property flags>
//   ENUM    <path> <cpp form> <name=value,...>
//
// Types: bool byte int int8 int16 int64 uint16 uint32 uint64 float double name str text, byte(<enum>),
// object(<class>), weak(<class>), lazy(<class>), asset(<class>), class(<meta class>), assetclass(<meta class>),
// interface(<class>), struct(<struct>), array[<inner>], delegate(<signature>), mcdelegate(<signature>)

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNDumpApi, Log, All);

static FString ApiType(UProperty* P)
{
	if (UArrayProperty* A = Cast<UArrayProperty>(P)) return TEXT("array[") + ApiType(A->Inner) + TEXT("]");
	if (UBoolProperty* B = Cast<UBoolProperty>(P)) return TEXT("bool");
	if (UByteProperty* By = Cast<UByteProperty>(P)) return By->Enum ? TEXT("byte(") + By->Enum->GetPathName() + TEXT(")") : FString(TEXT("byte"));
	if (Cast<UIntProperty>(P)) return TEXT("int");
	if (Cast<UInt8Property>(P)) return TEXT("int8");
	if (Cast<UInt16Property>(P)) return TEXT("int16");
	if (Cast<UInt64Property>(P)) return TEXT("int64");
	if (Cast<UUInt16Property>(P)) return TEXT("uint16");
	if (Cast<UUInt32Property>(P)) return TEXT("uint32");
	if (Cast<UUInt64Property>(P)) return TEXT("uint64");
	if (Cast<UFloatProperty>(P)) return TEXT("float");
	if (Cast<UDoubleProperty>(P)) return TEXT("double");
	if (Cast<UNameProperty>(P)) return TEXT("name");
	if (Cast<UStrProperty>(P)) return TEXT("str");
	if (Cast<UTextProperty>(P)) return TEXT("text");
	if (UClassProperty* C = Cast<UClassProperty>(P)) return TEXT("class(") + (C->MetaClass ? C->MetaClass->GetPathName() : FString()) + TEXT(")");
	if (UAssetClassProperty* AC = Cast<UAssetClassProperty>(P)) return TEXT("assetclass(") + (AC->MetaClass ? AC->MetaClass->GetPathName() : FString()) + TEXT(")");
	if (UWeakObjectProperty* W = Cast<UWeakObjectProperty>(P)) return TEXT("weak(") + (W->PropertyClass ? W->PropertyClass->GetPathName() : FString()) + TEXT(")");
	if (ULazyObjectProperty* L = Cast<ULazyObjectProperty>(P)) return TEXT("lazy(") + (L->PropertyClass ? L->PropertyClass->GetPathName() : FString()) + TEXT(")");
	if (UAssetObjectProperty* AO = Cast<UAssetObjectProperty>(P)) return TEXT("asset(") + (AO->PropertyClass ? AO->PropertyClass->GetPathName() : FString()) + TEXT(")");
	if (UObjectPropertyBase* O = Cast<UObjectPropertyBase>(P)) return TEXT("object(") + (O->PropertyClass ? O->PropertyClass->GetPathName() : FString()) + TEXT(")");
	if (UInterfaceProperty* I = Cast<UInterfaceProperty>(P)) return TEXT("interface(") + (I->InterfaceClass ? I->InterfaceClass->GetPathName() : FString()) + TEXT(")");
	if (UStructProperty* S = Cast<UStructProperty>(P)) return TEXT("struct(") + S->Struct->GetPathName() + TEXT(")");
	if (UDelegateProperty* D = Cast<UDelegateProperty>(P)) return TEXT("delegate(") + (D->SignatureFunction ? D->SignatureFunction->GetPathName() : FString()) + TEXT(")");
	if (UMulticastDelegateProperty* M = Cast<UMulticastDelegateProperty>(P)) return TEXT("mcdelegate(") + (M->SignatureFunction ? M->SignatureFunction->GetPathName() : FString()) + TEXT(")");
	return TEXT("?") + P->GetClass()->GetName();
}

static FString Clean(const FString& S)
{
	return S.Replace(TEXT("\t"), TEXT(" ")).Replace(TEXT("\n"), TEXT(" ")).Replace(TEXT("\r"), TEXT(" ")).Replace(TEXT("|"), TEXT("/"));
}

static void AppendMembers(FString& Out, UStruct* S)
{
	for (TFieldIterator<UProperty> P(S, EFieldIteratorFlags::ExcludeSuper); P; ++P)
	{
		Out += FString::Printf(TEXT("PROP\t%s\t%s\t0x%llX\t%d\n"), *P->GetName(), *ApiType(*P), (uint64)P->PropertyFlags, P->ArrayDim);
	}
}

void UHNImportCommandlet::DumpApi(const FString& OutFile)
{
	static const TCHAR* FuncMeta[] = { TEXT("CommutativeAssociativeBinaryOperator"), TEXT("ArrayParm"), TEXT("ArrayTypeDependentParams"),
		TEXT("CustomStructureParam"), TEXT("Latent"), TEXT("LatentInfo"), TEXT("DefaultToSelf"), TEXT("HidePin"), TEXT("WorldContext"),
		TEXT("ExpandEnumAsExecs"), TEXT("DeterminesOutputType"), TEXT("DynamicOutputParam"), TEXT("AutoCreateRefTerm"),
		TEXT("BlueprintInternalUseOnly"), TEXT("CompactNodeTitle"), TEXT("NativeMakeFunc"), TEXT("NativeBreakFunc"), TEXT("BlueprintProtected"),
		TEXT("UnsafeDuringActorConstruction"), TEXT("CallableWithoutWorldContext"), TEXT("InternalUseParam"), TEXT("Keywords") };
	FString Out;
	int32 NumFuncs = 0, NumClasses = 0, NumStructs = 0, NumEnums = 0;
	for (TObjectIterator<UStruct> It; It; ++It)
	{
		UStruct* S = *It;
		if (!S->GetOutermost()->GetName().StartsWith(TEXT("/Script/")) || S->IsA<UFunction>())
		{
			continue;
		}
		if (UClass* C = Cast<UClass>(S))
		{
			if (C->HasAnyClassFlags(CLASS_NewerVersionExists) || C->GetName().StartsWith(TEXT("SKEL_")) || C->GetName().StartsWith(TEXT("REINST_")))
			{
				continue;
			}
			Out += FString::Printf(TEXT("CLASS\t%s\t%s\t0x%08X\n"), *C->GetPathName(), C->GetSuperClass() ? *C->GetSuperClass()->GetPathName() : TEXT(""),
				(uint32)C->ClassFlags);
			AppendMembers(Out, C);
			NumClasses++;
			for (TFieldIterator<UFunction> F(C, EFieldIteratorFlags::ExcludeSuper); F; ++F)
			{
				FString Meta;
				for (const TCHAR* Key : FuncMeta)
				{
					if (F->HasMetaData(Key))
					{
						Meta += FString::Printf(TEXT("%s%s=%s"), Meta.IsEmpty() ? TEXT("") : TEXT("|"), Key, *Clean(F->GetMetaData(Key)));
					}
				}
				Out += FString::Printf(TEXT("FUNC\t%s\t%s\t0x%08X\t%s\n"), *C->GetPathName(), *F->GetName(), (uint32)F->FunctionFlags, *Meta);
				for (TFieldIterator<UProperty> P(*F); P; ++P)
				{
					Out += FString::Printf(TEXT("PARM\t%s\t%s\t0x%llX\t%d\n"), *P->GetName(), *ApiType(*P), (uint64)P->PropertyFlags, P->ArrayDim);
				}
				NumFuncs++;
			}
		}
		else if (UScriptStruct* SS = Cast<UScriptStruct>(S))
		{
			FString Meta;
			if (SS->HasMetaData(TEXT("HasNativeMake"))) Meta += TEXT("HasNativeMake=") + SS->GetMetaData(TEXT("HasNativeMake"));
			if (SS->HasMetaData(TEXT("HasNativeBreak"))) Meta += FString(Meta.IsEmpty() ? TEXT("") : TEXT("|")) + TEXT("HasNativeBreak=") + SS->GetMetaData(TEXT("HasNativeBreak"));
			Out += FString::Printf(TEXT("STRUCT\t%s\t%s\t%s\n"), *SS->GetPathName(), SS->GetSuperStruct() ? *SS->GetSuperStruct()->GetPathName() : TEXT(""), *Meta);
			AppendMembers(Out, SS);
			NumStructs++;
		}
	}
	// delegate signatures that are not members of a class (declared at file scope)
	for (TObjectIterator<UFunction> It; It; ++It)
	{
		UFunction* F = *It;
		if (!F->GetOutermost()->GetName().StartsWith(TEXT("/Script/")) || F->GetOuter()->IsA<UClass>())
		{
			continue;
		}
		Out += FString::Printf(TEXT("FUNC\t%s\t%s\t0x%08X\t\n"), *F->GetOuter()->GetPathName(), *F->GetName(), (uint32)F->FunctionFlags);
		for (TFieldIterator<UProperty> P(F); P; ++P)
		{
			Out += FString::Printf(TEXT("PARM\t%s\t%s\t0x%llX\t%d\n"), *P->GetName(), *ApiType(*P), (uint64)P->PropertyFlags, P->ArrayDim);
		}
		NumFuncs++;
	}
	for (TObjectIterator<UEnum> It; It; ++It)
	{
		if (!It->GetOutermost()->GetName().StartsWith(TEXT("/Script/")))
		{
			continue;
		}
		FString Names;
		for (int32 i = 0; i < It->NumEnums(); i++)
		{
			Names += (i ? TEXT(",") : TEXT("")) + It->GetEnum(i).ToString() + FString::Printf(TEXT("=%d"), It->GetValueByIndex(i));
		}
		Out += FString::Printf(TEXT("ENUM\t%s\t%d\t%s\n"), *It->GetPathName(), (int32)It->GetCppForm(), *Names);
		NumEnums++;
	}
	FFileHelper::SaveStringToFile(Out, *OutFile);
	UE_LOG(LogHNDumpApi, Display, TEXT("API written to %s: %d classes, %d structs, %d functions, %d enums"), *OutFile, NumClasses, NumStructs, NumFuncs, NumEnums);
}
