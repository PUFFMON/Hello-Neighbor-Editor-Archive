// Not part of the original game. HNImport -mode=matpatch: edits the graphs of materials and material functions from a
// patch file, for the Alpha 2 nodes whose values the cooker removed and no other graph has (worked out from the original's
// compiled shaders, then checked with -mode=shaders). One command per line, # starts a comment:
//
//   material <long package name>                    the material (or material function) the next lines edit
//   add <class> <node name> <x> <y>                 a new node (class without the MaterialExpression prefix)
//   remove <node name>
//   set <node name> <property> <value>               a value in the editor's text format (UProperty::ImportText)
//   link <node name|material> <input> <from node> <output index>
//                                                    connects an input (of a node, or the material's BaseColor etc.)
//   unlink <node name|material> <input>
//   place <node name> <index>                        the node's place in the material's node list (the others keep
//                                                    their order in the places left; the list's order is the order of
//                                                    the material's texture references, functions' textures included)
//
// Each material is saved after its lines.

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "Materials/MaterialExpression.h"
#include "Materials/MaterialExpressionMaterialFunctionCall.h"
#include "Materials/MaterialFunction.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNPatch, Log, All);

namespace
{
	// an input of a node or of the material (FExpressionInput, or FMaterialInput<T>, which starts with one); of a
	// function call, the function's input of that name
	FExpressionInput* FindInput(UObject* Owner, const FString& Name)
	{
		if (UMaterialExpressionMaterialFunctionCall* Call = Cast<UMaterialExpressionMaterialFunctionCall>(Owner))
		{
			for (FFunctionExpressionInput& In : Call->FunctionInputs)
			{
				if (In.Input.InputName == Name)
				{
					return &In.Input;
				}
			}
		}
		UStructProperty* P = FindField<UStructProperty>(Owner->GetClass(), *Name);
		if (!P)
		{
			return nullptr;
		}
		const FString StructName = P->Struct->GetName();
		if (StructName != TEXT("ExpressionInput") && !StructName.EndsWith(TEXT("MaterialInput")))
		{
			return nullptr;
		}
		return P->ContainerPtrToValuePtr<FExpressionInput>(Owner);
	}
}

int32 UHNImportCommandlet::PatchMaterials(const FString& PatchFile, const TArray<FString>& Only)
{
	TArray<FString> Lines;
	bool bSkipping = false;
	if (!FFileHelper::LoadANSITextFileToStrings(*PatchFile, nullptr, Lines))
	{
		UE_LOG(LogHNPatch, Error, TEXT("Cannot read %s"), *PatchFile);
		Errors++;
		return 0;
	}
	int32 Saved = 0;
	UObject* Asset = nullptr;
	UMaterial* Material = nullptr;
	UMaterialFunction* Function = nullptr;
	auto Expressions = [&]() -> TArray<UMaterialExpression*>& { return Material ? Material->Expressions : Function->FunctionExpressions; };
	auto FindNode = [&](const FString& Name) -> UMaterialExpression*
	{
		for (UMaterialExpression* E : Expressions())
		{
			if (E && E->GetName() == Name)
			{
				return E;
			}
		}
		return nullptr;
	};
	TMap<UMaterialExpression*, int32> Places;
	auto Finish = [&]()
	{
		if (!Asset)
		{
			return;
		}
		if (Places.Num() > 0)
		{
			TArray<UMaterialExpression*>& List = Expressions();
			TArray<UMaterialExpression*> Ordered;
			Ordered.SetNumZeroed(List.Num());
			bool bOK = true;
			for (const TPair<UMaterialExpression*, int32>& P : Places)
			{
				if (!Ordered.IsValidIndex(P.Value) || Ordered[P.Value])
				{
					UE_LOG(LogHNPatch, Error, TEXT("%s: cannot place %s at %d (%d nodes)"), *Asset->GetName(), *P.Key->GetName(), P.Value, List.Num());
					Errors++;
					bOK = false;
					break;
				}
				Ordered[P.Value] = P.Key;
			}
			if (bOK)
			{
				int32 Free = 0;
				for (UMaterialExpression* E : List)
				{
					if (!Places.Contains(E))
					{
						while (Ordered[Free])
						{
							Free++;
						}
						Ordered[Free] = E;
					}
				}
				List = Ordered;
			}
			Places.Empty();
		}
		if (Material)
		{
			Material->PostEditChange();
		}
		else
		{
			Function->PostEditChange();
		}
		Saved += SaveAsset(Asset) ? 1 : 0;
		Asset = nullptr;
		Material = nullptr;
		Function = nullptr;
	};

	for (int32 LineIndex = 0; LineIndex < Lines.Num(); LineIndex++)
	{
		FString Line = Lines[LineIndex];
		int32 Hash = INDEX_NONE;
		if (Line.FindChar(TEXT('#'), Hash))
		{
			Line = Line.Left(Hash);
		}
		TArray<FString> W;
		Line.ParseIntoArrayWS(W);
		if (W.Num() == 0)
		{
			continue;
		}
		const FString Where = FString::Printf(TEXT("%s:%d"), *FPaths::GetCleanFilename(PatchFile), LineIndex + 1);
		if (W[0] == TEXT("material") && W.Num() == 2)
		{
			Finish();
			bSkipping = Only.Num() > 0 && !Only.Contains(W[1]);
			if (bSkipping)
			{
				continue;
			}
			const FString ObjectPath = W[1] + TEXT(".") + FPackageName::GetLongPackageAssetName(W[1]);
			Asset = LoadObject<UObject>(nullptr, *ObjectPath);
			Material = Cast<UMaterial>(Asset);
			Function = Cast<UMaterialFunction>(Asset);
			if (!Material && !Function)
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: %s is not a material or material function"), *Where, *W[1]);
				Errors++;
				Asset = nullptr;
			}
			continue;
		}
		if (bSkipping)
		{
			continue;
		}
		if (!Asset)
		{
			UE_LOG(LogHNPatch, Error, TEXT("%s: no material"), *Where);
			Errors++;
			continue;
		}
		if (W[0] == TEXT("add") && W.Num() == 5)
		{
			UClass* Class = FindObject<UClass>(ANY_PACKAGE, *(TEXT("MaterialExpression") + W[1]));
			if (!Class || !Class->IsChildOf(UMaterialExpression::StaticClass()) || FindNode(W[2]))
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: cannot add %s %s"), *Where, *W[1], *W[2]);
				Errors++;
				continue;
			}
			UMaterialExpression* E = NewObject<UMaterialExpression>(Asset, Class, FName(*W[2]), RF_Transactional);
			E->Material = Material;
			E->Function = Function;
			E->MaterialExpressionEditorX = FCString::Atoi(*W[3]);
			E->MaterialExpressionEditorY = FCString::Atoi(*W[4]);
			E->UpdateMaterialExpressionGuid(true, true);
			Expressions().Add(E);
		}
		else if (W[0] == TEXT("remove") && W.Num() == 2)
		{
			UMaterialExpression* E = FindNode(W[1]);
			if (!E)
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: no node %s"), *Where, *W[1]);
				Errors++;
				continue;
			}
			Expressions().Remove(E);
			E->MarkPendingKill();
		}
		else if (W[0] == TEXT("set") && W.Num() >= 4)
		{
			UMaterialExpression* E = FindNode(W[1]);
			UProperty* P = E ? FindField<UProperty>(E->GetClass(), *W[2]) : nullptr;
			FString Value = W[3];
			for (int32 i = 4; i < W.Num(); i++)
			{
				Value += TEXT(" ") + W[i];
			}
			if (!P || !P->ImportText(*Value, P->ContainerPtrToValuePtr<void>(E), PPF_None, E))
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: cannot set %s.%s to %s"), *Where, *W[1], *W[2], *Value);
				Errors++;
			}
		}
		else if (W[0] == TEXT("place") && W.Num() == 3)
		{
			UMaterialExpression* E = FindNode(W[1]);
			if (!E)
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: no node %s"), *Where, *W[1]);
				Errors++;
				continue;
			}
			Places.Add(E, FCString::Atoi(*W[2]));
		}
		else if ((W[0] == TEXT("link") && W.Num() == 5) || (W[0] == TEXT("unlink") && W.Num() == 3))
		{
			UObject* Owner = W[1] == TEXT("material") ? (UObject*)Asset : (UObject*)FindNode(W[1]);
			FExpressionInput* Input = Owner ? FindInput(Owner, W[2]) : nullptr;
			if (!Input)
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: no input %s.%s"), *Where, *W[1], *W[2]);
				Errors++;
				continue;
			}
			if (W[0] == TEXT("unlink"))
			{
				Input->Expression = nullptr;
				continue;
			}
			UMaterialExpression* From = FindNode(W[3]);
			const int32 OutputIndex = FCString::Atoi(*W[4]);
			if (!From || !From->GetOutputs().IsValidIndex(OutputIndex))
			{
				UE_LOG(LogHNPatch, Error, TEXT("%s: no output %d of %s"), *Where, OutputIndex, *W[3]);
				Errors++;
				continue;
			}
			From->ConnectExpression(Input, OutputIndex);
		}
		else
		{
			UE_LOG(LogHNPatch, Error, TEXT("%s: cannot read '%s'"), *Where, *Lines[LineIndex]);
			Errors++;
		}
	}
	Finish();
	UE_LOG(LogHNPatch, Display, TEXT("Patched and saved %d asset(s)"), Saved);
	return Saved;
}
