// Not part of the original game. Editor data of the game's user-defined structs and enums:
//  - structs are created again with the editor's own tools, with the original variables: same property names
//    (FriendlyName_N_GUID), GUIDs and types, so tables and Blueprints that use them resolve as in the original
//  - enums (converted by ue4dec) get their display names back as editor metadata, from the cooked DisplayNames

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "AssetRegistryModule.h"
#include "Engine/UserDefinedStruct.h"
#include "Engine/UserDefinedEnum.h"
#include "Kismet2/StructureEditorUtils.h"
#include "Kismet2/EnumEditorUtils.h"
#include "EdGraphSchema_K2.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNData, Log, All);

static bool PinTypeOfKind(FHnxFile& Hnx, int32 PropIndex, FEdGraphPinType& Out)
{
	FHnxFile::FPropertyRecord R;
	if (!Hnx.PropertyRecord(PropIndex, R))
	{
		return false;
	}
	const UEdGraphSchema_K2* K2 = GetDefault<UEdGraphSchema_K2>();
	Out = FEdGraphPinType();
	if (R.Kind == TEXT("BoolProperty")) Out.PinCategory = K2->PC_Boolean;
	else if (R.Kind == TEXT("IntProperty")) Out.PinCategory = K2->PC_Int;
	else if (R.Kind == TEXT("FloatProperty")) Out.PinCategory = K2->PC_Float;
	else if (R.Kind == TEXT("NameProperty")) Out.PinCategory = K2->PC_Name;
	else if (R.Kind == TEXT("StrProperty")) Out.PinCategory = K2->PC_String;
	else if (R.Kind == TEXT("TextProperty")) Out.PinCategory = K2->PC_Text;
	else if (R.Kind == TEXT("ByteProperty")) { Out.PinCategory = K2->PC_Byte; Out.PinSubCategoryObject = R.Ref1 ? Hnx.Resolve(R.Ref1) : nullptr; }
	else if (R.Kind == TEXT("ObjectProperty")) { Out.PinCategory = K2->PC_Object; Out.PinSubCategoryObject = Hnx.Resolve(R.Ref1); }
	else if (R.Kind == TEXT("ClassProperty")) { Out.PinCategory = K2->PC_Class; Out.PinSubCategoryObject = Hnx.Resolve(R.Ref2); }
	else if (R.Kind == TEXT("StructProperty")) { Out.PinCategory = K2->PC_Struct; Out.PinSubCategoryObject = Hnx.Resolve(R.Ref1); }
	else return false;
	return true;
}

int32 UHNImportCommandlet::BuildUserStructs(FHnxFile& Hnx)
{
	int32 Built = 0;
	for (int32 i = 1; i <= Hnx.Objects.Num(); i++)
	{
		FHnxObject& SO = *Hnx.Get(i);
		if (SO.Kind != 1 || SO.Outer != 0 || SO.ClassPath != TEXT("/Script/Engine.UserDefinedStruct"))
		{
			continue;
		}
		FString PackageName;
		SO.Path.Split(TEXT("."), &PackageName, nullptr);
		UPackage* Package = NewAssetPackage(PackageName, SO.Name);
		UUserDefinedStruct* Struct = FStructureEditorUtils::CreateUserDefinedStruct(Package, FName(*SO.Name), RF_Public | RF_Standalone | RF_Transactional);
		Hnx.SetResolved(i, Struct);
		// the struct starts with one default member; the original members replace it
		TArray<FGuid> Initial;
		for (const FStructVariableDescription& D : FStructureEditorUtils::GetVarDesc(Struct)) Initial.Add(D.VarGuid);

		// members: property exports named FriendlyName_N_GUID, in the order they were added (N)
		TArray<int32> Props = Hnx.Children(i);
		Props.Sort([&](int32 A, int32 B)
		{
			TArray<FString> PA, PB;
			Hnx.Get(A)->Name.ParseIntoArray(PA, TEXT("_"), true);
			Hnx.Get(B)->Name.ParseIntoArray(PB, TEXT("_"), true);
			return PA.Num() >= 3 && PB.Num() >= 3 ? FCString::Atoi(*PA[PA.Num() - 2]) < FCString::Atoi(*PB[PB.Num() - 2]) : A < B;
		});
		for (int32 p : Props)
		{
			const FHnxObject& PO = *Hnx.Get(p);
			FEdGraphPinType Type;
			if (!PinTypeOfKind(Hnx, p, Type))
			{
				UE_LOG(LogHNData, Error, TEXT("%s: member %s has an unsupported type"), *SO.Name, *PO.Name);
				Errors++;
				continue;
			}
			FStructureEditorUtils::AddVariable(Struct, Type);
			FStructVariableDescription& Desc = FStructureEditorUtils::GetVarDesc(Struct).Last();
			TArray<FString> Parts;
			PO.Name.ParseIntoArray(Parts, TEXT("_"), true);
			FGuid Guid;
			FGuid::Parse(Parts.Last(), Guid);
			Desc.VarName = FName(*PO.Name);
			Desc.VarGuid = Guid;
			Desc.FriendlyName = PO.Name.Left(PO.Name.Len() - Parts.Last().Len() - Parts[Parts.Num() - 2].Len() - 2);
		}
		for (const FGuid& G : Initial) FStructureEditorUtils::RemoveVariable(Struct, G);
		Hnx.ApplyTags(i, Struct);   // Guid and the other tagged values of the cooked struct
		FStructureEditorUtils::CompileStructure(Struct);
		FAssetRegistryModule::AssetCreated(Struct);
		if (SaveAsset(Struct))
		{
			Built++;
			FString Members;
			for (TFieldIterator<UProperty> It(Struct); It; ++It) Members += It->GetName() + TEXT(" ");
			UE_LOG(LogHNData, Display, TEXT("Struct %s (guid %s): %s"), *Struct->GetPathName(), *Struct->Guid.ToString(), *Members);
		}
	}
	return Built;
}

int32 UHNImportCommandlet::FixUserEnums(FHnxFile& Hnx)
{
	int32 Fixed = 0;
	for (int32 i = 1; i <= Hnx.Objects.Num(); i++)
	{
		const FHnxObject& EO = *Hnx.Get(i);
		if (EO.Kind != 1 || EO.Outer != 0 || EO.ClassPath != TEXT("/Script/Engine.UserDefinedEnum"))
		{
			continue;
		}
		UUserDefinedEnum* Enum = LoadObject<UUserDefinedEnum>(nullptr, *EO.Path);
		if (!Enum)
		{
			UE_LOG(LogHNData, Error, TEXT("Could not load enum %s"), *EO.Path);
			Errors++;
			continue;
		}
		// the cooked enum keeps its display names in DisplayNames; loading in the editor rebuilds that array from the
		// (missing) metadata, so the original values come from the cooked data
		TArray<FString> Only;
		Only.Add(TEXT("DisplayNames"));
		Hnx.ApplyTags(i, Enum, Only);
		UArrayProperty* Prop = FindField<UArrayProperty>(Enum->GetClass(), TEXT("DisplayNames"));
		TArray<FText>* Names = Prop ? Prop->ContainerPtrToValuePtr<TArray<FText>>(Enum) : nullptr;
		const int32 Count = Enum->NumEnums() - 1;   // without _MAX
		TArray<FText> Original = Names ? *Names : TArray<FText>();
		for (int32 k = 0; k < Count && k < Original.Num(); k++)
		{
			FEnumEditorUtils::SetEnumeratorDisplayName(Enum, k, Original[k].ToString());   // 4.10 takes the display name as a string
		}
		Enum->MarkPackageDirty();
		if (SaveAsset(Enum))
		{
			Fixed++;
			FString Shown;
			for (int32 k = 0; k < Count; k++) Shown += Enum->GetEnumText(k).ToString() + TEXT(" ");
			UE_LOG(LogHNData, Display, TEXT("Enum %s: %s"), *Enum->GetPathName(), *Shown);
		}
	}
	return Fixed;
}
