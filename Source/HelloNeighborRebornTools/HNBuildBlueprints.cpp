// Not part of the original game. The game's Blueprints, rebuilt from the cooked classes (HNX): parent class, components
// (construction script nodes and their templates, inherited component overrides), variables with their flags, widget
// trees, class defaults; the graphs come from the bytecode (HNBuildGraphs.cpp). Values are applied with the engine's own
// tagged-property loader.

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "HNGraphBuilder.h"
#include "HNBlueprintJob.h"
#include "AssetRegistryModule.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/CompilerResultsLog.h"
#include "KismetCompilerModule.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"
#include "Engine/InheritableComponentHandler.h"
#include "WidgetBlueprint.h"
#include "Blueprint/WidgetTree.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Animation/WidgetAnimation.h"
#include "Animation/AnimBlueprint.h"
#include "Animation/AnimBlueprintGeneratedClass.h"
#include "Animation/Skeleton.h"
#include "K2Node_SwitchInteger.h"
#include "K2Node_CallParentFunction.h"
#include "K2Node_IfThenElse.h"
#include "K2Node_BreakStruct.h"
#include "K2Node_FunctionEntry.h"
#include "EdGraphUtilities.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNBlueprint, Log, All);

static UClass* FindGameClass(const TCHAR* Name)
{
	UClass* Class = FindObject<UClass>(nullptr, *(FString(TEXT("/Script/HelloNeighborReborn.")) + Name));
	checkf(Class, TEXT("Game class %s not found"), Name);
	return Class;
}

// ------------------------------------------------------------------------------------------------- pin types

static bool PinTypeOf(FHnxFile& Hnx, int32 PropIndex, FEdGraphPinType& Out, FString& Why)
{
	FHnxFile::FPropertyRecord R;
	if (!Hnx.PropertyRecord(PropIndex, R))
	{
		Why = TEXT("no property record");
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
	else if (R.Kind == TEXT("ByteProperty"))
	{
		Out.PinCategory = K2->PC_Byte;
		Out.PinSubCategoryObject = R.Ref1 ? Hnx.Resolve(R.Ref1) : nullptr;
	}
	else if (R.Kind == TEXT("ObjectProperty") || R.Kind == TEXT("WeakObjectProperty"))
	{
		Out.PinCategory = K2->PC_Object;
		Out.PinSubCategoryObject = Hnx.Resolve(R.Ref1);
	}
	else if (R.Kind == TEXT("ClassProperty"))
	{
		Out.PinCategory = K2->PC_Class;
		Out.PinSubCategoryObject = Hnx.Resolve(R.Ref2);
	}
	else if (R.Kind == TEXT("InterfaceProperty"))
	{
		Out.PinCategory = K2->PC_Interface;
		Out.PinSubCategoryObject = Hnx.Resolve(R.Ref1);
	}
	else if (R.Kind == TEXT("StructProperty"))
	{
		Out.PinCategory = K2->PC_Struct;
		Out.PinSubCategoryObject = Hnx.Resolve(R.Ref1);
	}
	else if (R.Kind == TEXT("ArrayProperty"))
	{
		if (!PinTypeOf(Hnx, R.Ref1, Out, Why))
		{
			return false;
		}
		Out.bIsArray = true;
		return true;
	}
	else
	{
		Why = R.Kind;
		return false;
	}
	if ((Out.PinCategory == K2->PC_Object || Out.PinCategory == K2->PC_Class || Out.PinCategory == K2->PC_Struct || Out.PinCategory == K2->PC_Interface)
		&& !Out.PinSubCategoryObject.IsValid())
	{
		Why = TEXT("type not found");
		return false;
	}
	return true;
}

// ------------------------------------------------------------------------------------------------- jobs


static void RemoveAllNodes(UBlueprint* BP, UEdGraph* Graph)
{
	TArray<UEdGraphNode*> Existing = Graph->Nodes;
	for (UEdGraphNode* N : Existing)
	{
		FBlueprintEditorUtils::RemoveNode(BP, N, true);
	}
}

// Construction script nodes, their component templates and the inherited-component overrides
void UHNImportCommandlet::RebuildComponents(FHnxFile& Hnx, FHNBlueprintJob& Job, TSet<FName>& ComponentVariables)
{
	UBlueprint* BP = Job.Blueprint;
	USimpleConstructionScript* SCS = BP->SimpleConstructionScript;
	const int32 CookedSCS = Hnx.ObjectTag(Job.ClassIndex, TEXT("SimpleConstructionScript"));
	if (SCS && CookedSCS)
	{
		Hnx.SetResolved(CookedSCS, SCS);
		const int32 CookedRoot = Hnx.ObjectTag(CookedSCS, TEXT("DefaultSceneRootNode"));
		TArray<int32> Templates, Nodes;
		for (int32 n : Hnx.Children(CookedSCS))
		{
			if (!Hnx.Get(n)->ClassPath.EndsWith(TEXT(".SCS_Node")))
			{
				continue;
			}
			const int32 TemplateIdx = Hnx.ObjectTag(n, TEXT("ComponentTemplate"));
			const FString VarName = Hnx.NameTag(n, TEXT("VariableName"));
			USCS_Node* Node = nullptr;
			if (n == CookedRoot && SCS->GetDefaultSceneRootNode())
			{
				Node = SCS->GetDefaultSceneRootNode();
			}
			else
			{
				FHnxObject* T = Hnx.Get(TemplateIdx);
				UClass* CompClass = T ? FindObject<UClass>(nullptr, *T->ClassPath) : nullptr;
				if (!CompClass && T)
				{
					CompClass = LoadObject<UClass>(nullptr, *T->ClassPath);
				}
				if (!CompClass)
				{
					UE_LOG(LogHNBlueprint, Error, TEXT("%s: component class of %s not found"), *Job.AssetName, *VarName);
					Errors++;
					continue;
				}
				Node = SCS->CreateNode(CompClass, FName(*VarName));
			}
			Hnx.SetResolved(n, Node);
			if (TemplateIdx)
			{
				Hnx.SetResolved(TemplateIdx, Node->ComponentTemplate);
				Templates.Add(TemplateIdx);
			}
			Nodes.Add(n);
			ComponentVariables.Add(FName(*VarName));
		}
		for (int32 t : Templates)
		{
			Hnx.ApplyTags(t, Hnx.Get(t)->Resolved);
		}
		for (int32 n : Nodes)
		{
			Hnx.ApplyTags(n, Hnx.Get(n)->Resolved);
		}
		Hnx.ApplyTags(CookedSCS, SCS);
	}

	// components overridden from a parent Blueprint
	const int32 CookedICH = Hnx.ObjectTag(Job.ClassIndex, TEXT("InheritableComponentHandler"));
	if (CookedICH)
	{
		UInheritableComponentHandler* ICH = BP->GetInheritableComponentHandler(true);
		Hnx.SetResolved(CookedICH, ICH);
		TArray<TPair<int32, int32>> Records;
		Hnx.StructArrayElements(CookedICH, TEXT("Records"), Records);
		const FHnxObject& ICHObj = *Hnx.Get(CookedICH);
		for (const TPair<int32, int32>& Rec : Records)
		{
			TArray<FHnxTag> Tags;
			Hnx.ParseTags(ICHObj.Tags, Rec.Key, Rec.Value, Tags);
			const FHnxTag* TemplateTag = Hnx.FindTag(Tags, TEXT("ComponentTemplate"));
			const FHnxTag* KeyTag = Hnx.FindTag(Tags, TEXT("ComponentKey"));
			if (!TemplateTag || !KeyTag)
			{
				continue;
			}
			const int32 TemplateIdx = Hnx.Int32At(ICHObj.Tags, TemplateTag->ValueOffset);
			TArray<FHnxTag> KeyTags;
			Hnx.ParseTags(ICHObj.Tags, KeyTag->ValueOffset, KeyTag->ValueOffset + KeyTag->Size, KeyTags);
			const FHnxTag* OwnerTag = Hnx.FindTag(KeyTags, TEXT("OwnerClass"));
			const FHnxTag* VarTag = Hnx.FindTag(KeyTags, TEXT("VariableName"));
			UClass* OwnerClass = OwnerTag ? Cast<UClass>(Hnx.Resolve(Hnx.Int32At(ICHObj.Tags, OwnerTag->ValueOffset))) : nullptr;
			const FName VarName = VarTag ? FName(*Hnx.NameAt(ICHObj.Tags, VarTag->ValueOffset)) : NAME_None;
			UBlueprint* OwnerBP = OwnerClass ? Cast<UBlueprint>(OwnerClass->ClassGeneratedBy) : nullptr;
			USCS_Node* ParentNode = OwnerBP && OwnerBP->SimpleConstructionScript ? OwnerBP->SimpleConstructionScript->FindSCSNode(VarName) : nullptr;
			if (!ParentNode)
			{
				UE_LOG(LogHNBlueprint, Error, TEXT("%s: inherited component %s not found"), *Job.AssetName, *VarName.ToString());
				Errors++;
				continue;
			}
			UActorComponent* Override = ICH->CreateOverridenComponentTemplate(FComponentKey(ParentNode));
			if (Override)
			{
				Hnx.SetResolved(TemplateIdx, Override);
				Hnx.ApplyTags(TemplateIdx, Override);
			}
		}
	}
}

// Event dispatcher: the multicast delegate variable and its signature graph (parameters of the cooked signature function)
static bool AddEventDispatcher(FHnxFile& Hnx, UBlueprint* BP, FName Name, int32 SignatureIdx, FString& Why)
{
	const UEdGraphSchema_K2* K2 = GetDefault<UEdGraphSchema_K2>();
	FEdGraphPinType DelegateType;
	DelegateType.PinCategory = K2->PC_MCDelegate;
	if (!FBlueprintEditorUtils::AddMemberVariable(BP, Name, DelegateType))
	{
		Why = TEXT("could not add the variable");
		return false;
	}
	UEdGraph* Graph = FBlueprintEditorUtils::CreateNewGraph(BP, Name, UEdGraph::StaticClass(), UEdGraphSchema_K2::StaticClass());
	Graph->bEditable = false;
	K2->CreateDefaultNodesForGraph(*Graph);
	K2->CreateFunctionGraphTerminators(*Graph, (UClass*)nullptr);
	K2->AddExtraFunctionFlags(Graph, (FUNC_BlueprintCallable | FUNC_BlueprintEvent | FUNC_Public));
	K2->MarkFunctionEntryAsEditable(Graph, true);
	BP->DelegateSignatureGraphs.Add(Graph);
	TArray<UK2Node_FunctionEntry*> Entries;
	Graph->GetNodesOfClass(Entries);
	TArray<int32> Params;
	uint32 Flags = 0;
	const bool bRecord = Hnx.FunctionRecord(SignatureIdx, Params, Flags);
	UE_LOG(LogHNBlueprint, Display, TEXT("%s: event dispatcher %s: %d entries, record %d, %d parameters"), *BP->GetName(), *Name.ToString(), Entries.Num(), bRecord ? 1 : 0, Params.Num());
	if (Entries.Num() == 1 && bRecord)
	{
		for (int32 p : Params)
		{
			FEdGraphPinType T;
			FString W;
			if (PinTypeOf(Hnx, p, T, W))
			{
				Entries[0]->CreateUserDefinedPin(Hnx.Get(p)->Name, T, EGPD_Output);
			}
			else
			{
				Why = TEXT("parameter ") + Hnx.Get(p)->Name + TEXT(": ") + W;
				return false;
			}
		}
	}
	return true;
}

// Member variables of the Blueprint (the generated class lists them in reverse order of creation). Widget Blueprints
// get the variables of their named widgets and animations from UMG itself.
void UHNImportCommandlet::RebuildVariables(FHnxFile& Hnx, FHNBlueprintJob& Job, const TSet<FName>& ComponentVariables)
{
	UBlueprint* BP = Job.Blueprint;
	// variables the timelines make (the component, its direction and tracks)
	TArray<FString> TimelineNames;
	for (int32 c : Hnx.Children(Job.ClassIndex))
	{
		if (Hnx.Get(c)->ClassPath.EndsWith(TEXT(".TimelineTemplate")) && Hnx.Get(c)->Name.EndsWith(TEXT("_Template")))
		{
			TimelineNames.Add(Hnx.Get(c)->Name.LeftChop(9));
		}
	}
	TSet<FString> WidgetNames;
	if (Job.bWidget)
	{
		const int32 Tree = Hnx.ObjectTag(Job.ClassIndex, TEXT("WidgetTree"));
		TArray<int32> Pending = Tree ? Hnx.Children(Tree) : TArray<int32>();
		while (Pending.Num() > 0)
		{
			const int32 w = Pending.Pop();
			WidgetNames.Add(Hnx.Get(w)->Name);
			Pending.Append(Hnx.Children(w));
		}
	}
	for (int32 k = Job.Properties.Num() - 1; k >= 0; k--)
	{
		const int32 PropIdx = Job.Properties[k];
		const FHnxObject* P = Hnx.Get(PropIdx);
		const FName Name(*P->Name);
		// (anim node properties come from the anim graph; <object>_ExecuteUbergraph_<class>_RefProperty is what the
		// compiler makes for a level Blueprint's reference to an actor of the level)
		if (P->Name == TEXT("UberGraphFrame") || ComponentVariables.Contains(Name) || WidgetNames.Contains(P->Name)
			|| (Job.bAnim && P->Name.StartsWith(TEXT("AnimGraphNode_"))) || (P->Name.EndsWith(TEXT("_RefProperty")) && P->Name.Contains(TEXT("_ExecuteUbergraph_"))))
		{
			continue;
		}
		bool bTimeline = false;
		for (const FString& T : TimelineNames)
		{
			bTimeline |= P->Name == T || P->Name.StartsWith(T + TEXT("_"));
		}
		if (bTimeline)
		{
			continue;
		}
		FHnxFile::FPropertyRecord Rec;
		Hnx.PropertyRecord(PropIdx, Rec);
		if (Job.bWidget && Rec.Kind == TEXT("ObjectProperty"))
		{
			UClass* Ref = Cast<UClass>(Hnx.Resolve(Rec.Ref1));
			if (Ref && Ref->GetName() == TEXT("WidgetAnimation"))
			{
				continue;   // UMG makes these from the Blueprint's animations
			}
		}
		FEdGraphPinType Type;
		FString Why;
		if (Rec.Kind == TEXT("MulticastDelegateProperty"))
		{
			if (!AddEventDispatcher(Hnx, BP, Name, Rec.Ref1, Why))
			{
				UE_LOG(LogHNBlueprint, Error, TEXT("%s: event dispatcher %s: %s"), *Job.AssetName, *P->Name, *Why);
				Errors++;
			}
			else
			{
				// the parameters from the graph file when the interchange file has no record of the signature
				AddDispatcherParamsFromGraphs(Job, Name);
			}
			continue;
		}
		if (!PinTypeOf(Hnx, PropIdx, Type, Why))
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: variable %s has an unsupported type (%s)"), *Job.AssetName, *P->Name, *Why);
			Errors++;
			continue;
		}
		if (!FBlueprintEditorUtils::AddMemberVariable(BP, Name, Type))
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: could not add variable %s"), *Job.AssetName, *P->Name);
			Errors++;
			continue;
		}
		FHnxFile::FPropertyRecord R;
		Hnx.PropertyRecord(PropIdx, R);
		const int32 VarIndex = FBlueprintEditorUtils::FindNewVariableIndex(BP, Name);
		if (VarIndex != INDEX_NONE)
		{
			FBPVariableDescription& Desc = BP->NewVariables[VarIndex];
			const uint64 Kept = CPF_Edit | CPF_BlueprintVisible | CPF_BlueprintReadOnly | CPF_Net | CPF_DisableEditOnTemplate | CPF_Transient |
				CPF_Config | CPF_DisableEditOnInstance | CPF_EditConst | CPF_SaveGame | CPF_RepNotify | CPF_Interp | CPF_NonTransactional;
			Desc.PropertyFlags = (Desc.PropertyFlags & ~Kept) | (R.Flags & Kept);
			if (!R.RepNotify.IsEmpty())
			{
				Desc.RepNotifyFunc = FName(*R.RepNotify);
			}
		}
	}
}

// Debugging aid: object references that do not point at objects, in every object of a package (they crash the compiler)
class FHNRefCheck : public FArchiveUObject
{
public:
	UObject* Current;
	int32 Found;
	FHNRefCheck() : Current(nullptr), Found(0)
	{
		ArIsObjectReferenceCollector = true;
	}
	virtual FArchive& operator<<(UObject*& Obj) override
	{
		if (Obj && !Obj->IsValidLowLevelFast())
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: bad object reference %p in %s"), *Current->GetPathName(), Obj,
				GetSerializedProperty() ? *GetSerializedProperty()->GetPathName() : TEXT("?"));
			Obj = nullptr;
			Found++;
		}
		return *this;
	}
};

// Keeps the objects the HNX entries stand for (and the Blueprints being built) alive through the garbage collections
// of the compiles: the builders hold them by plain pointers
struct FHNBuildReferences : public FGCObject
{
	FHnxFile& Hnx;
	TArray<FHNBlueprintJob>& Jobs;

	FHNBuildReferences(FHnxFile& InHnx, TArray<FHNBlueprintJob>& InJobs) : Hnx(InHnx), Jobs(InJobs) {}

	virtual void AddReferencedObjects(FReferenceCollector& Collector) override
	{
		for (FHnxObject& O : Hnx.Objects)
		{
			if (O.Resolved)
			{
				Collector.AddReferencedObject(O.Resolved);
			}
		}
		for (FHNBlueprintJob& J : Jobs)
		{
			if (J.Blueprint)
			{
				Collector.AddReferencedObject(J.Blueprint);
			}
		}
	}
};

// Debug aid (-hntrackreinst): logs when the editor's reinstancing copies of classes (REINST_*) are created and freed,
// and every garbage collection
struct FHNReinstTracker : public FUObjectArray::FUObjectCreateListener, public FUObjectArray::FUObjectDeleteListener
{
	// (an object being freed may outlive its class in the same purge: only the pointers are compared then)
	TMap<const UObjectBase*, FString> Live;

	virtual void NotifyUObjectCreated(const UObjectBase* Object, int32 Index) override
	{
		UClass* Class = Object->GetClass();
		if (GExitPurge || !Class || !Class->IsChildOf(UClass::StaticClass()))
		{
			return;
		}
		const FString Name = Object->GetFName().ToString();
		if (Name.StartsWith(TEXT("REINST_")))
		{
			Live.Add(Object, Name);
			UE_LOG(LogHNBlueprint, Display, TEXT("REINST created %p %s"), Object, *Name);
		}
	}
	virtual void NotifyUObjectDeleted(const UObjectBase* Object, int32 Index) override
	{
		if (const FString* Name = Live.Find(Object))
		{
			UE_LOG(LogHNBlueprint, Display, TEXT("REINST freed %p %s"), Object, **Name);
			Live.Remove(Object);
		}
	}
	static void PreGC() { UE_LOG(LogHNBlueprint, Display, TEXT("GC begins")); }
	static void PostGC() { UE_LOG(LogHNBlueprint, Display, TEXT("GC ends")); }
};

static int32 CheckReferences(UPackage* Package)
{
	TArray<UObject*> Objects;
	GetObjectsWithOuter(Package, Objects, true);
	FHNRefCheck Ar;
	for (UObject* O : Objects)
	{
		Ar.Current = O;
		O->Serialize(Ar);
	}
	return Ar.Found;
}

bool UHNImportCommandlet::CompileBlueprintChecked(UBlueprint* BP, bool bReport)
{
	if (const int32 Bad = CheckReferences(BP->GetOutermost()))
	{
		UE_LOG(LogHNBlueprint, Error, TEXT("%s: %d bad object references (cleared)"), *BP->GetName(), Bad);
		Errors++;
	}
	// the native parent's default object and its subobjects
	if (UObject* ParentCDO = BP->ParentClass ? BP->ParentClass->GetDefaultObject() : nullptr)
	{
		TArray<UObject*> Objects;
		GetObjectsWithOuter(ParentCDO, Objects, true);
		Objects.Add(ParentCDO);
		FHNRefCheck Ar;
		for (UObject* O : Objects)
		{
			Ar.Current = O;
			O->Serialize(Ar);
		}
		if (Ar.Found)
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: %d bad object references in the parent's defaults"), *BP->GetName(), Ar.Found);
			Errors++;
		}
	}
	FCompilerResultsLog Results;
	// the first round's messages are about Blueprints not compiled yet
	Results.bSilentMode = !bReport;
	// the editor's compile path: its reinstancer moves the old default object and every instance (component templates,
	// widgets in other widget trees) to a copy of the old class before the class is rebuilt, and replaces them afterwards.
	// Garbage is collected after every compile: the reinstancer recompiles child Blueprints with a collection of its own,
	// and a first collection there (of everything left over from the compiles before) frees classes it still uses.
	const bool bSkipGC = FParse::Param(FCommandLine::Get(), TEXT("hnskipgc"));
	FKismetEditorUtilities::CompileBlueprint(BP, false, bSkipGC, false, &Results);
	if (!bReport)
	{
		return BP->Status == BS_UpToDate || BP->Status == BS_UpToDateWithWarnings;
	}
	for (const TSharedRef<FTokenizedMessage>& Msg : Results.Messages)
	{
		if (Msg->GetSeverity() == EMessageSeverity::Error || Msg->GetSeverity() == EMessageSeverity::CriticalError)
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: %s"), *BP->GetName(), *Msg->ToText().ToString());
		}
		else if (Msg->GetSeverity() == EMessageSeverity::Warning || Msg->GetSeverity() == EMessageSeverity::PerformanceWarning)
		{
			UE_LOG(LogHNBlueprint, Warning, TEXT("%s: %s"), *BP->GetName(), *Msg->ToText().ToString());
		}
	}
	if (BP->Status != BS_UpToDate && BP->Status != BS_UpToDateWithWarnings)
	{
		UE_LOG(LogHNBlueprint, Error, TEXT("%s did not compile (status %d)"), *BP->GetPathName(), (int32)BP->Status);
		Errors++;
		return false;
	}
	return true;
}

// Widget tree of a widget Blueprint: every widget and slot with its original class, name and values
void UHNImportCommandlet::RebuildWidgetTree(FHnxFile& Hnx, FHNBlueprintJob& Job)
{
	UWidgetBlueprint* WBP = Cast<UWidgetBlueprint>(Job.Blueprint);
	const int32 CookedTree = Hnx.ObjectTag(Job.ClassIndex, TEXT("WidgetTree"));
	if (!WBP || !CookedTree)
	{
		return;
	}
	Hnx.SetResolved(CookedTree, WBP->WidgetTree);
	// all objects below the cooked tree, outer first
	TArray<int32> Pending = Hnx.Children(CookedTree);
	TArray<int32> Created;
	while (Pending.Num() > 0)
	{
		const int32 i = Pending[0];
		Pending.RemoveAt(0);
		FHnxObject& O = *Hnx.Get(i);
		UObject* Outer = Hnx.Get(O.Outer)->Resolved;
		UClass* Class = FindObject<UClass>(nullptr, *O.ClassPath);
		if (!Outer || !Class)
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: cannot create widget %s"), *Job.AssetName, *O.Path);
			Errors++;
			continue;
		}
		UObject* Obj = NewObject<UObject>(Outer, Class, FName(*O.Name), RF_Transactional);
		Hnx.SetResolved(i, Obj);
		Created.Add(i);
		Pending.Append(Hnx.Children(i));
	}
	for (int32 i : Created)
	{
		Hnx.ApplyTags(i, Hnx.Get(i)->Resolved);
	}
	Hnx.ApplyTags(CookedTree, WBP->WidgetTree);
}

// Animations of a widget Blueprint: the editor's animation objects (Name, its movie scene Name) rebuilt from the class's
// compiled copies (Name_INST) with every track, section and curve below them
void UHNImportCommandlet::RebuildWidgetAnimations(FHnxFile& Hnx, FHNBlueprintJob& Job)
{
	UWidgetBlueprint* WBP = Cast<UWidgetBlueprint>(Job.Blueprint);
	if (!WBP)
	{
		return;
	}
	for (int32 a : Hnx.Children(Job.ClassIndex))
	{
		FHnxObject& Cooked = *Hnx.Get(a);
		if (!Cooked.ClassPath.EndsWith(TEXT(".WidgetAnimation")))
		{
			continue;
		}
		const FString Name = Cooked.Name.EndsWith(TEXT("_INST")) ? Cooked.Name.LeftChop(5) : Cooked.Name;
		UWidgetAnimation* Anim = NewObject<UWidgetAnimation>(WBP, FName(*Name), RF_Transactional);
		Hnx.SetResolved(a, Anim);
		// the subobjects, outer first (the movie scene keeps its name)
		TArray<int32> Created;
		TArray<int32> Pending = Hnx.Children(a);
		while (Pending.Num() > 0)
		{
			const int32 i = Pending[0];
			Pending.RemoveAt(0);
			FHnxObject& O = *Hnx.Get(i);
			UObject* Outer = Hnx.Get(O.Outer)->Resolved;
			UClass* Class = FindObject<UClass>(nullptr, *O.ClassPath);
			if (!Outer || !Class)
			{
				UE_LOG(LogHNBlueprint, Error, TEXT("%s: cannot create %s"), *Job.AssetName, *O.Path);
				Errors++;
				continue;
			}
			UObject* Obj = NewObject<UObject>(Outer, Class, FName(*O.Name), RF_Transactional);
			Hnx.SetResolved(i, Obj);
			Created.Add(i);
			Pending.Append(Hnx.Children(i));
		}
		for (int32 i : Created)
		{
			Hnx.ApplyTags(i, Hnx.Get(i)->Resolved);
		}
		Hnx.ApplyTags(a, Anim);
		WBP->Animations.Add(Anim);
	}
}

int32 UHNImportCommandlet::BuildBlueprints(FHnxFile& Hnx)
{
	TArray<FHNBlueprintJob> Jobs;
	for (int32 i = 1; i <= Hnx.Objects.Num(); i++)
	{
		const FHnxObject& O = *Hnx.Get(i);
		const bool bBP = O.ClassPath == TEXT("/Script/Engine.BlueprintGeneratedClass");
		const bool bWidget = O.ClassPath == TEXT("/Script/UMG.WidgetBlueprintGeneratedClass");
		const bool bAnim = O.ClassPath == TEXT("/Script/Engine.AnimBlueprintGeneratedClass");
		if (O.Kind != 1 || O.Outer != 0 || !(bBP || bWidget || bAnim) || O.Path.StartsWith(TEXT("/Game/Maps/")))
		{
			continue;
		}
		FHNBlueprintJob Job;
		Job.ClassIndex = i;
		Job.bWidget = bWidget;
		Job.bAnim = bAnim;
		Hnx.ClassRecord(i, Job.SuperIndex, Job.Properties);
		O.Path.Split(TEXT("."), &Job.PackageName, nullptr);
		Job.AssetName = O.Name.EndsWith(TEXT("_C")) ? O.Name.LeftChop(2) : O.Name;
		Jobs.Add(Job);
	}

	// parents before children
	TArray<FHNBlueprintJob> Ordered;
	TSet<int32> Done;
	while (Ordered.Num() < Jobs.Num())
	{
		bool bProgress = false;
		for (const FHNBlueprintJob& J : Jobs)
		{
			if (Done.Contains(J.ClassIndex))
			{
				continue;
			}
			const FHnxObject* Super = Hnx.Get(J.SuperIndex);
			const bool bSuperPending = Super && Super->Kind == 1 && !Done.Contains(J.SuperIndex);
			if (!bSuperPending)
			{
				Ordered.Add(J);
				Done.Add(J.ClassIndex);
				bProgress = true;
			}
		}
		if (!bProgress)
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("Blueprint parent cycle"));
			Errors++;
			break;
		}
	}

	// Blueprint interfaces first: the Blueprints implementing them need their functions
	auto IsInterface = [&](const FHNBlueprintJob& J)
	{
		const FHnxObject* Super = Hnx.Get(J.SuperIndex);
		return Super && Super->Path == TEXT("/Script/CoreUObject.Interface");
	};
	Ordered.StableSort([&](const FHNBlueprintJob& A, const FHNBlueprintJob& B) { return IsInterface(A) && !IsInterface(B); });
	FHNBuildReferences References(Hnx, Ordered);
	static FHNReinstTracker Tracker;
	if (FParse::Param(FCommandLine::Get(), TEXT("hntrackreinst")))
	{
		GUObjectArray.AddUObjectCreateListener(&Tracker);
		GUObjectArray.AddUObjectDeleteListener(&Tracker);
		FCoreUObjectDelegates::PreGarbageCollect.AddStatic(&FHNReinstTracker::PreGC);
		FCoreUObjectDelegates::PostGarbageCollect.AddStatic(&FHNReinstTracker::PostGC);
	}

	// pass 1a: every Blueprint class exists before any is filled in (variables and defaults refer to each other's classes)
	for (FHNBlueprintJob& Job : Ordered)
	{
		UClass* Parent = Cast<UClass>(Hnx.Resolve(Job.SuperIndex));
		if (!Parent)
		{
			UE_LOG(LogHNBlueprint, Error, TEXT("%s: parent class not found"), *Job.AssetName);
			Errors++;
			continue;
		}
		UPackage* Package = NewAssetPackage(Job.PackageName, Job.AssetName);
		UClass* BPClass = Job.bWidget ? UWidgetBlueprint::StaticClass() : Job.bAnim ? UAnimBlueprint::StaticClass() : UBlueprint::StaticClass();
		UClass* GenClass = Job.bWidget ? UWidgetBlueprintGeneratedClass::StaticClass() : Job.bAnim ? UAnimBlueprintGeneratedClass::StaticClass() : UBlueprintGeneratedClass::StaticClass();
		// a Blueprint Interface derives from UInterface
		const EBlueprintType Type = Parent == UInterface::StaticClass() ? BPTYPE_Interface : BPTYPE_Normal;
		UBlueprint* BP = FKismetEditorUtilities::CreateBlueprint(Parent, Package, FName(*Job.AssetName), Type, BPClass, GenClass, FName(TEXT("HNImport")));
		Job.Blueprint = BP;
		if (UAnimBlueprint* AnimBP = Cast<UAnimBlueprint>(BP))
		{
			AnimBP->TargetSkeleton = Cast<USkeleton>(Hnx.Resolve(Hnx.ObjectTag(Job.ClassIndex, TEXT("TargetSkeleton"))));
			if (!AnimBP->TargetSkeleton)
			{
				UE_LOG(LogHNBlueprint, Error, TEXT("%s: skeleton not found"), *Job.AssetName);
				Errors++;
			}
		}
		Hnx.SetResolved(Job.ClassIndex, BP->GeneratedClass);
	}

	// pass 1b: components, variables, widget trees, graphs
	for (FHNBlueprintJob& Job : Ordered)
	{
		UBlueprint* BP = Job.Blueprint;
		if (!BP)
		{
			continue;
		}
		UClass* Parent = BP->ParentClass;
		for (UEdGraph* Graph : BP->UbergraphPages)
		{
			RemoveAllNodes(BP, Graph);
		}
		// a Blueprint whose class has no construction script function had no construction script graph (the Blueprint
		// editor adds one when such a Blueprint is opened)
		if (UEdGraph* UCS = FBlueprintEditorUtils::FindUserConstructionScript(BP))
		{
			bool bCookedUCS = false;
			for (int32 c : Hnx.Children(Job.ClassIndex))
			{
				bCookedUCS |= Hnx.Get(c)->Name == TEXT("UserConstructionScript");
			}
			if (!bCookedUCS)
			{
				UE_LOG(LogHNBlueprint, Display, TEXT("%s: no construction script"), *Job.AssetName);
				FBlueprintEditorUtils::RemoveGraph(BP, UCS, EGraphRemoveFlags::None);
			}
		}
		TSet<FName> ComponentVariables;
		// components of parent Blueprints are not variables of this one either
		for (UClass* C = Parent; C; C = C->GetSuperClass())
		{
			if (UBlueprint* PBP = Cast<UBlueprint>(C->ClassGeneratedBy))
			{
				if (PBP->SimpleConstructionScript)
				{
					for (USCS_Node* N : PBP->SimpleConstructionScript->GetAllNodes())
					{
						ComponentVariables.Add(N->VariableName);
					}
				}
			}
		}
		RebuildComponents(Hnx, Job, ComponentVariables);
		RebuildVariables(Hnx, Job, ComponentVariables);
		if (Job.bWidget)
		{
			RebuildWidgetTree(Hnx, Job);
			RebuildWidgetAnimations(Hnx, Job);
		}
		// the skeleton class must know the new variables and components before graph nodes reference them
		FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
		// functions, timelines and interfaces of every Blueprint before any graph: graphs call each other's functions
		BuildBlueprintSignatures(Hnx, Job);
	}

	// every class compiled once (silently) before any graph is built: nodes bound to another Blueprint's event dispatcher
	// take its parameters from that Blueprint's generated class
	CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	StaticExec(nullptr, TEXT("log LogBlueprint off"));
	for (FHNBlueprintJob& Job : Ordered)
	{
		if (Job.Blueprint)
		{
			CompileBlueprintChecked(Job.Blueprint, false);
		}
	}
	StaticExec(nullptr, TEXT("log LogBlueprint default"));

	// pass 1c: the graphs rebuilt from the bytecode
	for (FHNBlueprintJob& Job : Ordered)
	{
		if (Job.Blueprint)
		{
			BuildBlueprintGraphs(Hnx, Job);
			if (Job.bAnim)
			{
				BuildAnimGraph(Hnx, Job);
			}
		}
	}

	// pass 1d: compile (parents first; twice: the first round gives every class its functions and variables, which the
	// Blueprints using them need for the second). The copies of classes the editor made while the graphs were built go
	// first (lookups by name would find them); the first round's messages, including those of the compiles the editor
	// starts by itself (child and dependent Blueprints), are about Blueprints not compiled yet.
	CollectGarbage(GARBAGE_COLLECTION_KEEPFLAGS);
	StaticExec(nullptr, TEXT("log LogBlueprint off"));
	for (FHNBlueprintJob& Job : Ordered)
	{
		if (Job.Blueprint)
		{
			UE_LOG(LogHNBlueprint, Display, TEXT("Compiling %s"), *Job.AssetName);
			CompileBlueprintChecked(Job.Blueprint, false);
		}
	}
	StaticExec(nullptr, TEXT("log LogBlueprint default"));
	for (FHNBlueprintJob& Job : Ordered)
	{
		UBlueprint* BP = Job.Blueprint;
		if (!BP)
		{
			continue;
		}
		CompileBlueprintChecked(BP, true);
		// the generated class keeps the cooked class's identity for later references
		Hnx.SetResolved(Job.ClassIndex, BP->GeneratedClass);
	}

	// the graphs were built against the skeleton classes of the Blueprints they use (the generated classes get their
	// functions only when compiled); skeleton classes are transient, so what the graphs save must be the generated
	// classes (as when the editor makes a graph): every class a Blueprint made (skeleton, old copies) -> its generated class
	{
		TMap<UObject*, UObject*> ToGenerated;
		for (TObjectIterator<UClass> It; It; ++It)
		{
			UBlueprint* Owner = Cast<UBlueprint>(It->ClassGeneratedBy);
			if (Owner && Owner->GeneratedClass && *It != Owner->GeneratedClass)
			{
				ToGenerated.Add(*It, Owner->GeneratedClass);
			}
		}
		int32 Replaced = 0;
		for (FHNBlueprintJob& Job : Ordered)
		{
			if (!Job.Blueprint)
			{
				continue;
			}
			TArray<UEdGraph*> Graphs;
			Job.Blueprint->GetAllGraphs(Graphs);
			for (UEdGraph* Graph : Graphs)
			{
				FArchiveReplaceObjectRef<UObject> Ar(Graph, ToGenerated, false, true, true);
				Replaced += Ar.GetCount();
			}
		}
		UE_LOG(LogHNBlueprint, Display, TEXT("Graphs: %d references to skeleton classes now name the generated classes"), Replaced);
	}

	// functions and properties a generated class kept from an earlier compile but no longer has (the compiler can drop a
	// function, e.g. a construction script that only calls the parent's) are not saved with it
	for (FHNBlueprintJob& Job : Ordered)
	{
		UClass* Class = Job.Blueprint ? Job.Blueprint->GeneratedClass : nullptr;
		if (!Class)
		{
			continue;
		}
		TSet<UObject*> Fields;
		for (UField* F = Class->Children; F; F = F->Next)
		{
			Fields.Add(F);
		}
		TArray<UObject*> Subobjects;
		GetObjectsWithOuter(Class, Subobjects, false);
		for (UObject* S : Subobjects)
		{
			if ((S->IsA<UFunction>() || S->IsA<UProperty>()) && !Fields.Contains(S))
			{
				UE_LOG(LogHNBlueprint, Display, TEXT("%s: %s is left from an earlier compile"), *Job.AssetName, *S->GetName());
				S->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
				S->SetFlags(RF_Transient);
			}
		}
	}

	// pass 2: class defaults (they can reference other Blueprints' classes), then save
	int32 Saved = 0;
	for (FHNBlueprintJob& Job : Ordered)
	{
		UBlueprint* BP = Job.Blueprint;
		if (!BP || !BP->GeneratedClass)
		{
			continue;
		}
		UObject* CDO = BP->GeneratedClass->GetDefaultObject();
		const FString CookedCDOPath = Job.PackageName + TEXT(".Default__") + Hnx.Get(Job.ClassIndex)->Name;
		const int32 CookedCDO = Hnx.FindIndex(CookedCDOPath);
		// (of an anim Blueprint's defaults, the values of its anim nodes come from the graph nodes: the compiler writes them)
		if (CookedCDO)
		{
			Hnx.SetResolved(CookedCDO, CDO);
			TArray<int32> Subs = Hnx.Children(CookedCDO);
			for (int32 s : Subs)
			{
				UObject* Sub = StaticFindObjectFast(UObject::StaticClass(), CDO, FName(*Hnx.Get(s)->Name));
				if (Sub)
				{
					Hnx.SetResolved(s, Sub);
				}
				else
				{
					UE_LOG(LogHNBlueprint, Warning, TEXT("%s: default subobject %s does not exist any more"), *Job.AssetName, *Hnx.Get(s)->Name);
				}
			}
			for (int32 s : Subs)
			{
				if (UObject* Sub = Hnx.Get(s)->Resolved)
				{
					Hnx.ApplyTags(s, Sub);
				}
			}
			if (Job.bAnim)
			{
				TArray<FString> Values = Hnx.TagNames(CookedCDO);
				Values.RemoveAll([](const FString& V) { return V.StartsWith(TEXT("AnimGraphNode_")); });
				Hnx.ApplyTags(CookedCDO, CDO, Values);
			}
			else
			{
				Hnx.ApplyTags(CookedCDO, CDO);
			}
			CDO->PostEditChange();
		}
		BP->MarkPackageDirty();
		FAssetRegistryModule::AssetCreated(BP);
		// debug aid: -hndebugbp=<Blueprint> lists what its generated class holds when it is saved
		FString DebugBP;
		if (FParse::Value(FCommandLine::Get(), TEXT("hndebugbp="), DebugBP) && DebugBP == Job.AssetName)
		{
			TArray<UObject*> Subobjects;
			GetObjectsWithOuter(BP->GetOutermost(), Subobjects, true);
			for (UObject* S : Subobjects)
			{
				if (S->IsA<UFunction>())
				{
					UStruct* Super = Cast<UStruct>(S)->GetSuperStruct();
					UE_LOG(LogHNBlueprint, Display, TEXT("  %s (super %s, flags 0x%X)"), *S->GetPathName(), Super ? *Super->GetPathName() : TEXT("none"), (uint32)S->GetFlags());
				}
			}
			for (UField* F = BP->GeneratedClass->Children; F; F = F->Next)
			{
				UE_LOG(LogHNBlueprint, Display, TEXT("  field %s"), *F->GetName());
			}
		}
		if (SaveAsset(BP))
		{
			Saved++;
			UE_LOG(LogHNBlueprint, Display, TEXT("Blueprint %s (parent %s): %d components, %d variables"), *BP->GetPathName(),
				*BP->ParentClass->GetName(), BP->SimpleConstructionScript ? BP->SimpleConstructionScript->GetAllNodes().Num() : 0, BP->NewVariables.Num());
		}
	}
	return Saved;
}

// The graphs are rebuilt from the cooked bytecode in HNBuildGraphs.cpp (-graphs=<file of ue4dec bp-graphs>); without it
// the Blueprints keep their data only.
