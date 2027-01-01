// Not part of the original game. Blueprint graphs rebuilt from the original bytecode: the converter (ue4dec bp-graphs)
// decodes every function's Kismet bytecode back into the nodes of the editor graphs (events, calls, variables, flow
// control, struct and array makers, the StandardMacros loops, widget creation, delegates, input keys, timelines), with
// their pin values, links and positions; this file creates those nodes in the rebuilt Blueprints.
//
// Two steps for every Blueprint: the signatures (function graphs with their parameters and locals, timelines,
// implemented interfaces) for all Blueprints first, so that calls between Blueprints find their functions on the
// skeleton classes; then the nodes.

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "HNBlueprintJob.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_Event.h"
#include "K2Node_CustomEvent.h"
#include "K2Node_ComponentBoundEvent.h"
#include "K2Node_ActorBoundEvent.h"
#include "K2Node_InputKey.h"
#include "K2Node_Timeline.h"
#include "K2Node_CallFunction.h"
#include "K2Node_CallArrayFunction.h"
#include "K2Node_CallParentFunction.h"
#include "K2Node_CommutativeAssociativeBinaryOperator.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "K2Node_IfThenElse.h"
#include "K2Node_ExecutionSequence.h"
#include "K2Node_DynamicCast.h"
#include "K2Node_ClassDynamicCast.h"
#include "K2Node_SwitchInteger.h"
#include "K2Node_SwitchEnum.h"
#include "K2Node_SwitchString.h"
#include "K2Node_SwitchName.h"
#include "K2Node_MakeStruct.h"
#include "K2Node_BreakStruct.h"
#include "K2Node_MakeArray.h"
#include "K2Node_Select.h"
#include "K2Node_MacroInstance.h"
#include "K2Node_AddComponent.h"
#include "K2Node_BaseMCDelegate.h"
#include "K2Node_CallDelegate.h"
#include "K2Node_AddDelegate.h"
#include "K2Node_RemoveDelegate.h"
#include "K2Node_ClearDelegate.h"
#include "K2Node_CreateDelegate.h"
#include "K2Node_Self.h"
#include "K2Node_FunctionEntry.h"
#include "K2Node_FunctionResult.h"
#include "K2Node_ConstructObjectFromClass.h"
#include "Engine/TimelineTemplate.h"
#include "Curves/CurveFloat.h"
#include "Curves/CurveVector.h"
#include "Curves/CurveLinearColor.h"
#include "Animation/AnimBlueprint.h"
#include "Animation/AnimInstance.h"
#include "K2Node_Literal.h"
#include "K2Node_MatineeController.h"
#include "Engine/LevelScriptBlueprint.h"
#include "Matinee/MatineeActor.h"
#include "AnimGraphNode_Base.h"
#include "K2Node_AnimGetter.h"
#include "K2Node_SpawnActorFromClass.h"
#include "K2Node_AIMoveTo.h"
#include "K2Node_InputAction.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNGraphs, Log, All);

namespace
{
	struct FNodeDesc
	{
		int32 Id;
		FString Kind;
		int32 X, Y;
		TMap<FString, FString> Opt;
		FNodeDesc() : Id(0), X(0), Y(0) {}
		FString O(const TCHAR* Key) const { const FString* V = Opt.Find(Key); return V ? *V : FString(); }
	};

	struct FInDesc
	{
		int32 Node;
		FString Pin, Kind, Lit, SrcPin;
		int32 Src;
		FInDesc() : Node(0), Src(0) {}
	};

	struct FExecDesc
	{
		int32 Node, Dst;
		FString Pin, DstPin;
		FExecDesc() : Node(0), Dst(0) {}
	};

	struct FGraphDesc
	{
		FString Kind, Name, Signature;
		uint32 Flags;
		TArray<TArray<FString>> Params;   // in|out, name, type
		TArray<TArray<FString>> Locals;   // name, type
		TArray<FNodeDesc> Nodes;
		TArray<FInDesc> Ins;
		TArray<FExecDesc> Execs;
		FGraphDesc() : Flags(0) {}
	};

	struct FBPDesc
	{
		FString Path, ClassPath;
		TArray<FString> Interfaces;
		TMap<FString, FString> Dispatchers;   // event dispatcher -> its parameters (name:type;...)
		TArray<FGraphDesc> Graphs;
	};

	TMap<FString, FBPDesc> GDescs;
	FString GDescFile;

	FString Unescape(const FString& S)
	{
		FString R;
		R.Reserve(S.Len());
		for (int32 i = 0; i < S.Len(); i++)
		{
			const TCHAR C = S[i];
			if (C == TEXT('\\') && i + 1 < S.Len())
			{
				const TCHAR N = S[++i];
				R.AppendChar(N == TEXT('t') ? TEXT('\t') : N == TEXT('n') ? TEXT('\n') : N == TEXT('r') ? TEXT('\r') : N);
			}
			else
			{
				R.AppendChar(C);
			}
		}
		return R;
	}

	bool LoadDescs(const FString& File)
	{
		if (GDescFile == File)
		{
			return true;
		}
		GDescs.Empty();
		GDescFile = File;
		FString Text;
		if (!FFileHelper::LoadFileToString(Text, *File))
		{
			UE_LOG(LogHNGraphs, Error, TEXT("Cannot read %s"), *File);
			return false;
		}
		TArray<FString> Lines;
		Text.ParseIntoArrayLines(Lines, false);
		FBPDesc* BP = nullptr;
		FGraphDesc* G = nullptr;
		for (const FString& Line : Lines)
		{
			TArray<FString> F;
			Line.ParseIntoArray(F, TEXT("\t"), false);
			if (F.Num() == 0)
			{
				continue;
			}
			for (FString& S : F)
			{
				S = Unescape(S);
			}
			const FString& T = F[0];
			if (T == TEXT("BP") && F.Num() >= 3)
			{
				BP = &GDescs.Add(F[1]);
				BP->Path = F[1];
				BP->ClassPath = F[2];
				G = nullptr;
			}
			else if (T == TEXT("DISPATCHER") && BP && F.Num() >= 2)
			{
				BP->Dispatchers.Add(F[1], F.Num() >= 3 ? F[2] : FString());
			}
			else if (T == TEXT("IFACE") && BP && F.Num() >= 2)
			{
				BP->Interfaces.Add(F[1]);
			}
			else if (T == TEXT("GRAPH") && BP && F.Num() >= 5)
			{
				G = &BP->Graphs[BP->Graphs.AddDefaulted()];
				G->Kind = F[1];
				G->Name = F[2];
				G->Signature = F[3];
				G->Flags = FParse::HexNumber(*F[4].Mid(2));
			}
			else if (T == TEXT("GPARAM") && G && F.Num() >= 4)
			{
				TArray<FString> P;
				P.Add(F[1]); P.Add(F[2]); P.Add(F[3]);
				G->Params.Add(P);
			}
			else if (T == TEXT("GLOCAL") && G && F.Num() >= 3)
			{
				TArray<FString> L;
				L.Add(F[1]); L.Add(F[2]);
				G->Locals.Add(L);
			}
			else if (T == TEXT("NODE") && G && F.Num() >= 5)
			{
				FNodeDesc& N = G->Nodes[G->Nodes.AddDefaulted()];
				N.Id = FCString::Atoi(*F[1]);
				N.Kind = F[2];
				N.X = FCString::Atoi(*F[3]);
				N.Y = FCString::Atoi(*F[4]);
				for (int32 i = 5; i < F.Num(); i++)
				{
					FString K, V;
					if (F[i].Split(TEXT("="), &K, &V))
					{
						N.Opt.Add(K, V);
					}
				}
			}
			else if (T == TEXT("IN") && G && F.Num() >= 4)
			{
				FInDesc& I = G->Ins[G->Ins.AddDefaulted()];
				I.Node = FCString::Atoi(*F[1]);
				I.Pin = F[2];
				I.Kind = F[3];
				if (I.Kind == TEXT("link") && F.Num() >= 6)
				{
					I.Src = FCString::Atoi(*F[4]);
					I.SrcPin = F[5];
				}
				else if (F.Num() >= 5)
				{
					I.Lit = F[4];
				}
			}
			else if (T == TEXT("EXEC") && G && F.Num() >= 5)
			{
				FExecDesc& E = G->Execs[G->Execs.AddDefaulted()];
				E.Node = FCString::Atoi(*F[1]);
				E.Pin = F[2];
				E.Dst = FCString::Atoi(*F[3]);
				E.DstPin = F[4];
			}
		}
		UE_LOG(LogHNGraphs, Display, TEXT("Graphs of %d Blueprints read from %s"), GDescs.Num(), *File);
		return true;
	}

	template <class T>
	T* FindOrLoad(const FString& Path)
	{
		if (Path.IsEmpty())
		{
			return nullptr;
		}
		T* O = FindObject<T>(nullptr, *Path);
		if (!O)
		{
			O = LoadObject<T>(nullptr, *Path, nullptr, LOAD_NoWarn | LOAD_Quiet);
		}
		return O;
	}

	// the class to look functions and properties up in: the skeleton class of a Blueprint that is being built
	UClass* LookupClass(UClass* C)
	{
		if (UBlueprint* BP = C ? Cast<UBlueprint>(C->ClassGeneratedBy) : nullptr)
		{
			if (BP->SkeletonGeneratedClass)
			{
				return BP->SkeletonGeneratedClass;
			}
		}
		return C;
	}

	UFunction* FindFunctionByPath(const FString& Path)
	{
		FString Owner, Name;
		if (!Path.Split(TEXT(":"), &Owner, &Name, ESearchCase::CaseSensitive, ESearchDir::FromEnd))
		{
			return nullptr;
		}
		UClass* C = LookupClass(FindOrLoad<UClass>(Owner));
		return C ? C->FindFunctionByName(FName(*Name)) : nullptr;
	}

	bool InnerOf(const FString& S, const TCHAR* Kind, FString& Out)
	{
		const FString Prefix = FString(Kind) + TEXT("(");
		if (S.StartsWith(Prefix) && S.EndsWith(TEXT(")")))
		{
			Out = S.Mid(Prefix.Len(), S.Len() - Prefix.Len() - 1);
			return true;
		}
		return false;
	}

	bool PinTypeFromText(const FString& S, FEdGraphPinType& Out)
	{
		const UEdGraphSchema_K2* K2 = GetDefault<UEdGraphSchema_K2>();
		Out = FEdGraphPinType();
		if (S.StartsWith(TEXT("array[")) && S.EndsWith(TEXT("]")))
		{
			if (!PinTypeFromText(S.Mid(6, S.Len() - 7), Out))
			{
				return false;
			}
			Out.bIsArray = true;
			return true;
		}
		FString P;
		if (S == TEXT("bool")) Out.PinCategory = K2->PC_Boolean;
		else if (S == TEXT("int")) Out.PinCategory = K2->PC_Int;
		else if (S == TEXT("float")) Out.PinCategory = K2->PC_Float;
		else if (S == TEXT("name")) Out.PinCategory = K2->PC_Name;
		else if (S == TEXT("str")) Out.PinCategory = K2->PC_String;
		else if (S == TEXT("text")) Out.PinCategory = K2->PC_Text;
		else if (S == TEXT("byte")) Out.PinCategory = K2->PC_Byte;
		else if (InnerOf(S, TEXT("byte"), P)) { Out.PinCategory = K2->PC_Byte; Out.PinSubCategoryObject = FindOrLoad<UEnum>(P); }
		else if (InnerOf(S, TEXT("object"), P) || InnerOf(S, TEXT("weak"), P) || InnerOf(S, TEXT("lazy"), P)) { Out.PinCategory = K2->PC_Object; Out.PinSubCategoryObject = FindOrLoad<UClass>(P); }
		else if (InnerOf(S, TEXT("asset"), P)) { Out.PinCategory = K2->PC_Asset; Out.PinSubCategoryObject = FindOrLoad<UClass>(P); }
		else if (InnerOf(S, TEXT("class"), P)) { Out.PinCategory = K2->PC_Class; Out.PinSubCategoryObject = FindOrLoad<UClass>(P); }
		else if (InnerOf(S, TEXT("assetclass"), P)) { Out.PinCategory = K2->PC_AssetClass; Out.PinSubCategoryObject = FindOrLoad<UClass>(P); }
		else if (InnerOf(S, TEXT("interface"), P)) { Out.PinCategory = K2->PC_Interface; Out.PinSubCategoryObject = FindOrLoad<UClass>(P); }
		else if (InnerOf(S, TEXT("struct"), P)) { Out.PinCategory = K2->PC_Struct; Out.PinSubCategoryObject = FindOrLoad<UScriptStruct>(P); }
		else return false;
		if ((Out.PinCategory == K2->PC_Object || Out.PinCategory == K2->PC_Class || Out.PinCategory == K2->PC_Struct ||
			Out.PinCategory == K2->PC_Interface || Out.PinCategory == K2->PC_Asset || Out.PinCategory == K2->PC_AssetClass) && !Out.PinSubCategoryObject.IsValid())
		{
			return false;
		}
		return true;
	}

	// One graph being built
	struct FGraphBuild
	{
		UBlueprint* BP;
		UEdGraph* Graph;
		const FGraphDesc* D;
		int32& Errors;
		TMap<int32, UEdGraphNode*> Nodes;
		TMap<int32, const FNodeDesc*> NodeDescs;
		const UEdGraphSchema_K2* K2;
		FHnxFile& Hnx;
		// nodes that exist already (anim nodes whose pins get values), and the anim nodes by the compiler's numbering
		TMap<int32, UEdGraphNode*> Existing;
		const TArray<UAnimGraphNode_Base*>* AnimNodesByIndex;
		// inputs a node took when it was made ("<node id>.<pin>"), not pins of their own
		TSet<FString> Handled;

		FGraphBuild(UBlueprint* InBP, UEdGraph* InGraph, const FGraphDesc* InD, int32& InErrors, FHnxFile& InHnx)
			: BP(InBP), Graph(InGraph), D(InD), Errors(InErrors), K2(GetDefault<UEdGraphSchema_K2>()), Hnx(InHnx), AnimNodesByIndex(nullptr)
		{
		}

		void Error(const FString& Msg)
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s.%s: %s"), *BP->GetName(), *Graph->GetName(), *Msg);
			Errors++;
		}

		void Warning(const FString& Msg)
		{
			UE_LOG(LogHNGraphs, Warning, TEXT("%s.%s: %s"), *BP->GetName(), *Graph->GetName(), *Msg);
		}

		template <class T>
		T* Make(const FNodeDesc& N, TFunctionRef<void(T*)> Setup)
		{
			FGraphNodeCreator<T> C(*Graph);
			T* Node = C.CreateNode(false);
			Node->NodePosX = N.X;
			Node->NodePosY = N.Y;
			Setup(Node);
			C.Finalize();
			return Node;
		}

		UK2Node_FunctionEntry* FindEntry()
		{
			for (UEdGraphNode* N : Graph->Nodes)
			{
				if (UK2Node_FunctionEntry* E = Cast<UK2Node_FunctionEntry>(N))
				{
					return E;
				}
			}
			return nullptr;
		}

		UEdGraphNode* CreateNode(const FNodeDesc& N);
		UEdGraphPin* FindPin(UEdGraphNode* Node, const FString& Name, EEdGraphPinDirection Dir);
		void SetLiteral(UEdGraphPin* Pin, const FInDesc& In);
		void Build();
	};

	UClass* ClassOpt(const FString& Path) { return FindOrLoad<UClass>(Path); }

	// Gives a node the original's object name (bound events: it is part of their function's name); a node made earlier
	// under that name gets another one (only those nodes' names mean something)
	void TakeOriginalName(UEdGraphNode* Node, const FString& Name)
	{
		if (Name.IsEmpty() || Node->GetFName() == FName(*Name))
		{
			return;
		}
		if (UObject* Occupant = StaticFindObjectFast(nullptr, Node->GetOuter(), FName(*Name)))
		{
			Occupant->Rename(*MakeUniqueObjectName(Occupant->GetOuter(), Occupant->GetClass()).ToString(), nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
		}
		Node->Rename(*Name, nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
	}

	UEdGraphNode* FGraphBuild::CreateNode(const FNodeDesc& N)
	{
		const FString& K = N.Kind;
		// debugging aid: -hnskip=<Blueprint>:<kind>+<kind>,... leaves those nodes out
		FString Skip;
		if (FParse::Value(FCommandLine::Get(), TEXT("hnskip="), Skip))
		{
			TArray<FString> Rules;
			Skip.ParseIntoArray(Rules, TEXT(","), true);
			for (const FString& Rule : Rules)
			{
				FString Name, Kinds;
				if (Rule.Split(TEXT(":"), &Name, &Kinds) && Name == BP->GetName() && (Kinds == TEXT("*") || (TEXT("+") + Kinds + TEXT("+")).Contains(TEXT("+") + K + TEXT("+"))))
				{
					return nullptr;
				}
			}
		}
		if (K == TEXT("entry"))
		{
			UK2Node_FunctionEntry* E = FindEntry();
			if (E)
			{
				E->NodePosX = N.X;
				E->NodePosY = N.Y;
			}
			else
			{
				Error(TEXT("no function entry"));
			}
			return E;
		}
		if (K == TEXT("result"))
		{
			UK2Node_FunctionEntry* E = FindEntry();
			UK2Node_FunctionResult* R = Make<UK2Node_FunctionResult>(N, [&](UK2Node_FunctionResult* Node)
			{
				if (E)
				{
					Node->SignatureClass = E->SignatureClass;
					Node->SignatureName = E->SignatureName;
				}
			});
			// a function of the Blueprint: the result pins are the function's outputs
			if (D->Signature.IsEmpty())
			{
				for (const TArray<FString>& P : D->Params)
				{
					FEdGraphPinType T;
					if (P[0] == TEXT("out") && PinTypeFromText(P[2], T) && !R->FindPin(P[1]))
					{
						R->CreateUserDefinedPin(P[1], T, EGPD_Input, false);
					}
				}
			}
			return R;
		}
		if (K == TEXT("event"))
		{
			UFunction* F = FindFunctionByPath(N.O(TEXT("func")));
			if (!F)
			{
				Error(TEXT("event function not found: ") + N.O(TEXT("func")));
				return nullptr;
			}
			UClass* Owner = F->GetOwnerClass();
			if (UBlueprint* OwnerBP = Cast<UBlueprint>(Owner->ClassGeneratedBy))
			{
				Owner = OwnerBP->GeneratedClass;
				// an event of an interface the Blueprint implements: the interface declares it (compiled, unlike the
				// classes of the Blueprints being built)
				for (const FBPInterfaceDescription& I : OwnerBP->ImplementedInterfaces)
				{
					UFunction* IF = I.Interface ? I.Interface->FindFunctionByName(F->GetFName()) : nullptr;
					if (IF)
					{
						F = IF;
						Owner = I.Interface;
						break;
					}
				}
			}
			UK2Node_Event* Ev = Make<UK2Node_Event>(N, [&](UK2Node_Event* Node)
			{
				Node->EventReference.SetExternalMember(F->GetFName(), Owner);
				Node->bOverrideFunction = true;
			});
			int32 Inputs = 0;
			for (TFieldIterator<UProperty> It(F); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
			{
				Inputs += !It->HasAnyPropertyFlags(CPF_OutParm) || It->HasAnyPropertyFlags(CPF_ReferenceParm);
			}
			if (Ev->Pins.Num() < 2 + Inputs)
			{
				UFunction* Sig = Ev->FindEventSignatureFunction();
				Warning(FString::Printf(TEXT("event %s: %d pins for %d inputs (function %s in %s, owner %s, signature %s)"), *F->GetName(), Ev->Pins.Num(), Inputs,
					*F->GetPathName(), *F->GetOwnerClass()->GetPathName(), *Owner->GetPathName(), Sig ? *Sig->GetPathName() : TEXT("none")));
			}
			return Ev;
		}
		if (K == TEXT("customevent"))
		{
			// made with the signatures (other Blueprints call it; anim notify events are plain event nodes)
			for (UEdGraphNode* Existing : Graph->Nodes)
			{
				UK2Node_Event* CE = Cast<UK2Node_Event>(Existing);
				if (CE && !CE->bOverrideFunction && CE->CustomFunctionName == FName(*N.O(TEXT("name"))))
				{
					CE->NodePosX = N.X;
					CE->NodePosY = N.Y;
					return CE;
				}
			}
			UK2Node_CustomEvent* E = Make<UK2Node_CustomEvent>(N, [&](UK2Node_CustomEvent* Node)
			{
				Node->CustomFunctionName = FName(*N.O(TEXT("name")));
				const uint32 Flags = FParse::HexNumber(*N.O(TEXT("flags")).Mid(2));
				Node->FunctionFlags |= Flags & (FUNC_Net | FUNC_NetReliable | FUNC_NetMulticast | FUNC_NetServer | FUNC_NetClient | FUNC_BlueprintAuthorityOnly | FUNC_BlueprintCosmetic);
			});
			TArray<FString> Params;
			N.O(TEXT("params")).ParseIntoArray(Params, TEXT(";"), true);
			for (const FString& P : Params)
			{
				FString Name, Type;
				FEdGraphPinType T;
				if (P.Split(TEXT(":"), &Name, &Type) && PinTypeFromText(Type, T))
				{
					E->CreateUserDefinedPin(Name, T, EGPD_Output, false);
				}
				else
				{
					Error(TEXT("custom event parameter ") + P);
				}
			}
			return E;
		}
		if (K == TEXT("boundevent"))
		{
			UClass* Self = BP->SkeletonGeneratedClass ? BP->SkeletonGeneratedClass : BP->GeneratedClass;
			const FName Component(*N.O(TEXT("component")));
			const FName Delegate(*N.O(TEXT("delegate")));
			UObjectProperty* CompProp = FindField<UObjectProperty>(Self, Component);
			UClass* CompClass = CompProp ? CompProp->PropertyClass : ClassOpt(N.O(TEXT("componentclass")));
			UMulticastDelegateProperty* Del = CompClass ? FindField<UMulticastDelegateProperty>(LookupClass(CompClass), Delegate) : nullptr;
			// the bound function: BndEvt__<component>_<node name>_<delegate signature>
			const FString Func = N.O(TEXT("func"));
			FString NodeName, Signature;
			const int32 At = Func.Find(TEXT("_K2Node_ComponentBoundEvent_"));
			if (At != INDEX_NONE)
			{
				int32 End = At + 28;
				while (End < Func.Len() && FChar::IsDigit(Func[End])) End++;
				NodeName = Func.Mid(At + 1, End - At - 1);
				Signature = Func.Mid(End + 1);
			}
			if (!CompProp && !Del)
			{
				// a component the original no longer had (deleted with its bound events left in the graph, which still
				// compiled): the native class whose delegate of that name has the signature
				for (TObjectIterator<UClass> It; It && !Del; ++It)
				{
					UMulticastDelegateProperty* P = It->HasAnyClassFlags(CLASS_Native) ? FindField<UMulticastDelegateProperty>(*It, Delegate) : nullptr;
					if (P && P->GetOwnerClass() == *It && P->SignatureFunction && P->SignatureFunction->GetName() == Signature)
					{
						Del = P;
					}
				}
				if (Del)
				{
					Warning(TEXT("bound event of ") + Component.ToString() + TEXT(", which the Blueprint does not have (as in the original)"));
				}
			}
			if (!Del)
			{
				Error(TEXT("bound event ") + Component.ToString() + TEXT(".") + Delegate.ToString() + TEXT(" not found"));
				return nullptr;
			}
			UK2Node_ComponentBoundEvent* E = Make<UK2Node_ComponentBoundEvent>(N, [&](UK2Node_ComponentBoundEvent* Node)
			{
				if (CompProp)
				{
					Node->InitializeComponentBoundEventParams(CompProp, Del);
				}
				else
				{
					// (what InitializeComponentBoundEventParams sets, without the component's property)
					Node->ComponentPropertyName = Component;
					Node->DelegatePropertyName = Del->GetFName();
					Node->DelegateOwnerClass = CastChecked<UClass>(Del->GetOuter())->GetAuthoritativeClass();
					Node->EventReference.SetFromField<UFunction>(Del->SignatureFunction, false);
					Node->bOverrideFunction = false;
					Node->bInternalEvent = true;
				}
			});
			TakeOriginalName(E, NodeName);
			E->CustomFunctionName = FName(*Func);
			return E;
		}
		// a level Blueprint's event bound to a delegate of an actor of the level (BndEvt__<actor>_<node>_<signature>)
		if (K == TEXT("actorevent"))
		{
			ULevelScriptBlueprint* LevelBP = Cast<ULevelScriptBlueprint>(BP);
			ULevel* EventLevel = LevelBP ? Cast<ULevel>(LevelBP->GetOuter()) : nullptr;
			AActor* Actor = EventLevel ? FindObject<AActor>(EventLevel, *N.O(TEXT("actor"))) : nullptr;
			const FString Func = N.O(TEXT("func"));
			UMulticastDelegateProperty* Del = nullptr;
			for (TFieldIterator<UMulticastDelegateProperty> It(Actor ? Actor->GetClass() : AActor::StaticClass()); It && Actor && !Del; ++It)
			{
				if (It->SignatureFunction && It->SignatureFunction->GetName() == N.O(TEXT("signature")))
				{
					Del = *It;
				}
			}
			if (!Actor || !Del)
			{
				Error(TEXT("actor bound event ") + N.O(TEXT("actor")) + TEXT(" ") + N.O(TEXT("signature")) + TEXT(" not found"));
				return nullptr;
			}
			UK2Node_ActorBoundEvent* E = Make<UK2Node_ActorBoundEvent>(N, [&](UK2Node_ActorBoundEvent* Node) { Node->InitializeActorBoundEventParams(Actor, Del); });
			const int32 At = Func.Find(TEXT("_K2Node_ActorBoundEvent_"));
			int32 End = At + 24;
			while (End < Func.Len() && FChar::IsDigit(Func[End])) End++;
			TakeOriginalName(E, At != INDEX_NONE ? Func.Mid(At + 1, End - At - 1) : FString());
			E->CustomFunctionName = FName(*Func);
			return E;
		}
		if (K == TEXT("inputkey"))
		{
			return Make<UK2Node_InputKey>(N, [&](UK2Node_InputKey* Node)
			{
				Node->InputKey = FKey(FName(*N.O(TEXT("key"))));
				Node->bShift = N.O(TEXT("shift")) == TEXT("1");
				Node->bControl = N.O(TEXT("ctrl")) == TEXT("1");
				Node->bAlt = N.O(TEXT("alt")) == TEXT("1");
				Node->bCommand = N.O(TEXT("cmd")) == TEXT("1");
				Node->bConsumeInput = N.O(TEXT("consume")) != TEXT("0");
				Node->bExecuteWhenPaused = N.O(TEXT("paused")) == TEXT("1");
				Node->bOverrideParentBinding = N.O(TEXT("override")) != TEXT("0");
			});
		}
		if (K == TEXT("inputaction"))
		{
			return Make<UK2Node_InputAction>(N, [&](UK2Node_InputAction* Node)
			{
				Node->InputActionName = FName(*N.O(TEXT("action")));
				Node->bConsumeInput = N.O(TEXT("consume")) != TEXT("0");
				Node->bExecuteWhenPaused = N.O(TEXT("paused")) == TEXT("1");
				Node->bOverrideParentBinding = N.O(TEXT("override")) != TEXT("0");
			});
		}
		if (K == TEXT("timeline"))
		{
			const FName Name(*N.O(TEXT("name")));
			if (!BP->FindTimelineTemplateByVariableName(Name))
			{
				Error(TEXT("timeline template missing: ") + Name.ToString());
			}
			return Make<UK2Node_Timeline>(N, [&](UK2Node_Timeline* Node) { Node->TimelineName = Name; });
		}
		if (K == TEXT("call") || K == TEXT("addcomponent"))
		{
			UFunction* F = FindFunctionByPath(N.O(TEXT("func")));
			if (!F)
			{
				Error(TEXT("function not found: ") + N.O(TEXT("func")));
				return nullptr;
			}
			if (K == TEXT("addcomponent"))
			{
				// the component template of the node (a subobject of the generated class, named in TemplateName)
				const FString TemplateName = N.O(TEXT("template"));
				UActorComponent* Template = BP->FindTemplateByName(FName(*TemplateName));
				if (!Template)
				{
					for (int32 i = 1; i <= Hnx.Objects.Num(); i++)
					{
						const FHnxObject* O = Hnx.Get(i);
						if (O->Name == TemplateName && Hnx.Get(O->Outer) && Hnx.Get(O->Outer)->Path == BP->GeneratedClass->GetPathName())
						{
							UClass* TemplateClass = FindOrLoad<UClass>(O->ClassPath);
							if (TemplateClass)
							{
								Template = NewObject<UActorComponent>(BP->GeneratedClass, TemplateClass, FName(*TemplateName), RF_ArchetypeObject | RF_Transactional | RF_Public);
								BP->ComponentTemplates.Add(Template);
								Hnx.SetResolved(i, Template);
								Hnx.ApplyTags(i, Template);
							}
							break;
						}
					}
					if (!Template)
					{
						Error(TEXT("component template not found: ") + TemplateName);
					}
				}
				UK2Node_AddComponent* A = Make<UK2Node_AddComponent>(N, [&](UK2Node_AddComponent* Node) { Node->SetFromFunction(F); });
				if (UEdGraphPin* P = A->FindPin(TEXT("TemplateName")))
				{
					P->DefaultValue = TemplateName;
				}
				A->ReconstructNode();
				return A;
			}
			if (N.O(TEXT("parent")) == TEXT("1"))
			{
				return Make<UK2Node_CallParentFunction>(N, [&](UK2Node_CallParentFunction* Node) { Node->SetFromFunction(F); });
			}
			if (F->HasMetaData(TEXT("ArrayParm")))
			{
				return Make<UK2Node_CallArrayFunction>(N, [&](UK2Node_CallArrayFunction* Node) { Node->SetFromFunction(F); });
			}
			if (F->HasMetaData(TEXT("CommutativeAssociativeBinaryOperator")))
			{
				return Make<UK2Node_CommutativeAssociativeBinaryOperator>(N, [&](UK2Node_CommutativeAssociativeBinaryOperator* Node) { Node->SetFromFunction(F); });
			}
			return Make<UK2Node_CallFunction>(N, [&](UK2Node_CallFunction* Node) { Node->SetFromFunction(F); });
		}
		if (K == TEXT("createwidget"))
		{
			UClass* NodeClass = FindObject<UClass>(ANY_PACKAGE, TEXT("K2Node_CreateWidget"));
			UClass* WidgetClass = ClassOpt(N.O(TEXT("class")));
			if (!NodeClass)
			{
				Error(TEXT("K2Node_CreateWidget not found"));
				return nullptr;
			}
			UK2Node_ConstructObjectFromClass* C = NewObject<UK2Node_ConstructObjectFromClass>(Graph, NodeClass);
			C->CreateNewGuid();
			C->NodePosX = N.X;
			C->NodePosY = N.Y;
			Graph->AddNode(C, false, false);
			C->PostPlacedNewNode();
			C->AllocateDefaultPins();
			if (UEdGraphPin* ClassPin = C->GetClassPin())
			{
				if (WidgetClass)
				{
					K2->TrySetDefaultObject(*ClassPin, WidgetClass);
				}
			}
			return C;
		}
		if (K == TEXT("varget") || K == TEXT("varset"))
		{
			const FName Var(*N.O(TEXT("var")));
			auto Setup = [&](UK2Node_Variable* Node)
			{
				if (N.O(TEXT("local")) == TEXT("1"))
				{
					Node->VariableReference.SetLocalMember(Var, Graph->GetName(), FBlueprintEditorUtils::FindLocalVariableGuidByName(BP, Graph, Var));
				}
				else if (N.O(TEXT("self")) == TEXT("1"))
				{
					Node->VariableReference.SetSelfMember(Var);
				}
				else
				{
					UClass* Owner = ClassOpt(N.O(TEXT("owner")));
					if (UBlueprint* OwnerBP = Owner ? Cast<UBlueprint>(Owner->ClassGeneratedBy) : nullptr)
					{
						Owner = OwnerBP->GeneratedClass;
					}
					Node->VariableReference.SetExternalMember(Var, Owner);
				}
			};
			if (K == TEXT("varget"))
			{
				return Make<UK2Node_VariableGet>(N, [&](UK2Node_VariableGet* Node) { Setup(Node); });
			}
			return Make<UK2Node_VariableSet>(N, [&](UK2Node_VariableSet* Node) { Setup(Node); });
		}
		if (K == TEXT("branch")) return Make<UK2Node_IfThenElse>(N, [](UK2Node_IfThenElse*) {});
		if (K == TEXT("sequence"))
		{
			UK2Node_ExecutionSequence* S = Make<UK2Node_ExecutionSequence>(N, [](UK2Node_ExecutionSequence*) {});
			int32 Outputs = 2;
			for (const FExecDesc& E : D->Execs)
			{
				if (E.Node == N.Id && E.Pin.StartsWith(TEXT("then ")))
				{
					Outputs = FMath::Max(Outputs, FCString::Atoi(*E.Pin.Mid(5)) + 1);
				}
			}
			for (int32 i = 2; i < Outputs; i++)
			{
				S->AddPinToExecutionNode();
			}
			return S;
		}
		if (K == TEXT("cast") || K == TEXT("classcast"))
		{
			UClass* Target = ClassOpt(N.O(TEXT("class")));
			if (!Target)
			{
				Error(TEXT("cast class not found: ") + N.O(TEXT("class")));
				return nullptr;
			}
			if (K == TEXT("classcast"))
			{
				return Make<UK2Node_ClassDynamicCast>(N, [&](UK2Node_ClassDynamicCast* Node) { Node->TargetType = Target; });
			}
			return Make<UK2Node_DynamicCast>(N, [&](UK2Node_DynamicCast* Node) { Node->TargetType = Target; });
		}
		if (K == TEXT("switchint"))
		{
			TArray<FString> Cases;
			N.O(TEXT("cases")).ParseIntoArray(Cases, TEXT("|"), true);
			int32 Min = MAX_int32, Max = MIN_int32;
			for (const FString& C : Cases)
			{
				Min = FMath::Min(Min, FCString::Atoi(*C));
				Max = FMath::Max(Max, FCString::Atoi(*C));
			}
			UK2Node_SwitchInteger* S = Make<UK2Node_SwitchInteger>(N, [&](UK2Node_SwitchInteger* Node)
			{
				Node->StartIndex = Cases.Num() > 0 ? Min : 0;
			});
			for (int32 i = Cases.Num() > 0 ? Min : 0; Cases.Num() > 0 && i <= Max; i++)
			{
				S->AddPinToSwitchNode();
			}
			return S;
		}
		if (K == TEXT("switchenum"))
		{
			UEnum* Enum = FindOrLoad<UEnum>(N.O(TEXT("enum")));
			if (!Enum)
			{
				Error(TEXT("switch enum not found: ") + N.O(TEXT("enum")));
				return nullptr;
			}
			bool bDefault = false;
			for (const FExecDesc& E : D->Execs)
			{
				bDefault |= E.Node == N.Id && E.Pin == TEXT("Default");
			}
			return Make<UK2Node_SwitchEnum>(N, [&](UK2Node_SwitchEnum* Node)
			{
				// UK2Node_SwitchEnum::SetEnum (not exported)
				Node->Enum = Enum;
				Node->EnumEntries.Empty();
				Node->EnumFriendlyNames.Empty();
				for (int32 i = 0; i < Enum->NumEnums() - 1; ++i)
				{
					if (Enum->HasMetaData(TEXT("Hidden"), i) || Enum->HasMetaData(TEXT("Spacer"), i))
					{
						continue;
					}
					const FString Name = Enum->GetEnumName(i);
					Node->EnumEntries.Add(FName(*Name));
					const FText Friendly = Enum->GetEnumText(i);
					Node->EnumFriendlyNames.Add(Friendly.IsEmpty() ? FText::FromString(Name) : Friendly);
				}
				Node->bHasDefaultPin = bDefault;
			});
		}
		if (K == TEXT("switchstring") || K == TEXT("switchname"))
		{
			TArray<FString> Cases;
			N.O(TEXT("cases")).ParseIntoArray(Cases, TEXT("|"), false);
			if (K == TEXT("switchstring"))
			{
				return Make<UK2Node_SwitchString>(N, [&](UK2Node_SwitchString* Node) { Node->PinNames = Cases; });
			}
			return Make<UK2Node_SwitchName>(N, [&](UK2Node_SwitchName* Node)
			{
				for (const FString& C : Cases) Node->PinNames.Add(FName(*C));
			});
		}
		if (K == TEXT("makestruct") || K == TEXT("breakstruct"))
		{
			UScriptStruct* St = FindOrLoad<UScriptStruct>(N.O(TEXT("struct")));
			if (!St)
			{
				Error(TEXT("struct not found: ") + N.O(TEXT("struct")));
				return nullptr;
			}
			// UE 4.12 shows struct members as optional pins: a Make Struct assigns exactly the visible ones (an override
			// flag of a member, bOverride_X, is set when the member's override is enabled), a Break Struct shows at least the
			// used ones
			TMap<FName, FString> Used;
			for (const FInDesc& In : D->Ins)
			{
				if (K == TEXT("makestruct") && In.Node == N.Id)
				{
					Used.Add(FName(*In.Pin), In.Lit);
				}
				else if (K == TEXT("breakstruct") && In.Kind == TEXT("link") && In.Src == N.Id)
				{
					Used.Add(FName(*In.SrcPin), FString());
				}
			}
			UK2Node* S = K == TEXT("makestruct") ? (UK2Node*)Make<UK2Node_MakeStruct>(N, [&](UK2Node_MakeStruct* Node) { Node->StructType = St; })
				: (UK2Node*)Make<UK2Node_BreakStruct>(N, [&](UK2Node_BreakStruct* Node) { Node->StructType = St; });
			UArrayProperty* OptProp = FindField<UArrayProperty>(S->GetClass(), TEXT("ShowPinForProperties"));
			TArray<FOptionalPinFromProperty> NoOpts;
			TArray<FOptionalPinFromProperty>& Opts = OptProp ? *OptProp->ContainerPtrToValuePtr<TArray<FOptionalPinFromProperty>>(S) : NoOpts;
			bool bChanged = false;
			for (FOptionalPinFromProperty& Opt : Opts)
			{
				const bool bShow = Used.Contains(Opt.PropertyName) || (K == TEXT("breakstruct") && Opt.bShowPin);
				bChanged |= Opt.bShowPin != bShow;
				Opt.bShowPin = bShow;
				UProperty* Member = St->FindPropertyByName(Opt.PropertyName);
				FString Condition = Member ? Member->GetMetaData(TEXT("EditCondition")) : FString();
				Condition.RemoveFromStart(TEXT("!"));
				if (K == TEXT("makestruct") && Opt.bHasOverridePin && !Condition.IsEmpty())
				{
					const FString* Override = Used.Find(FName(*Condition));
					Opt.bIsOverridePinVisible = Override != nullptr;
					Opt.bIsOverrideEnabled = Override && Override->ToBool();
					Opt.bIsSetValuePinVisible = bShow;
					if (Override)
					{
						Handled.Add(FString::Printf(TEXT("%d.%s"), N.Id, *Condition));
					}
					bChanged = true;
				}
			}
			if (bChanged)
			{
				S->ReconstructNode();
			}
			for (const TPair<FName, FString>& U : Used)
			{
				if (!S->FindPin(U.Key.ToString()) && !Handled.Contains(FString::Printf(TEXT("%d.%s"), N.Id, *U.Key.ToString())))
				{
					FString State;
					for (const FOptionalPinFromProperty& Opt : Opts)
					{
						if (Opt.PropertyName == U.Key)
						{
							State = FString::Printf(TEXT("show %d, toggle %d, override pin %d (visible %d, enabled %d), value visible %d"), Opt.bShowPin, Opt.bCanToggleVisibility,
								Opt.bHasOverridePin, Opt.bIsOverridePinVisible, Opt.bIsOverrideEnabled, Opt.bIsSetValuePinVisible);
						}
					}
					Error(FString::Printf(TEXT("%s: member %s has no pin (%s; %d entries, %d pins)"), *S->GetName(), *U.Key.ToString(), State.IsEmpty() ? TEXT("no entry") : *State,
						Opts.Num(), S->Pins.Num()));
				}
			}
			return S;
		}
		if (K == TEXT("makearray"))
		{
			const int32 Count = FMath::Max(1, FCString::Atoi(*N.O(TEXT("count"))));
			return Make<UK2Node_MakeArray>(N, [&](UK2Node_MakeArray* Node) { Node->NumInputs = Count; });
		}
		if (K == TEXT("select"))
		{
			const int32 Count = FMath::Max(2, FCString::Atoi(*N.O(TEXT("count"))));
			UK2Node_Select* S = Make<UK2Node_Select>(N, [](UK2Node_Select*) {});
			for (int32 i = 2; i < Count; i++)
			{
				S->AddOptionPinToNode();
			}
			return S;
		}
		if (K == TEXT("macro"))
		{
			static UBlueprint* Macros = LoadObject<UBlueprint>(nullptr, TEXT("/Engine/EditorBlueprintResources/StandardMacros.StandardMacros"));
			UEdGraph* MacroGraph = nullptr;
			if (Macros)
			{
				for (UEdGraph* G : Macros->MacroGraphs)
				{
					if (G->GetName() == N.O(TEXT("macro")))
					{
						MacroGraph = G;
					}
				}
			}
			if (!MacroGraph)
			{
				Error(TEXT("macro not found: ") + N.O(TEXT("macro")));
				return nullptr;
			}
			return Make<UK2Node_MacroInstance>(N, [&](UK2Node_MacroInstance* Node) { Node->SetMacroGraph(MacroGraph); });
		}
		if (K == TEXT("calldelegate") || K == TEXT("adddelegate") || K == TEXT("removedelegate") || K == TEXT("cleardelegate"))
		{
			const bool bSelf = N.O(TEXT("self")) == TEXT("1");
			UClass* Owner = LookupClass(ClassOpt(N.O(TEXT("owner"))));
			UMulticastDelegateProperty* Prop = Owner ? FindField<UMulticastDelegateProperty>(Owner, FName(*N.O(TEXT("var")))) : nullptr;
			if (!Prop)
			{
				Error(TEXT("event dispatcher not found: ") + N.O(TEXT("owner")) + TEXT(".") + N.O(TEXT("var")));
				return nullptr;
			}
			if (K == TEXT("calldelegate")) return Make<UK2Node_CallDelegate>(N, [&](UK2Node_CallDelegate* Node) { Node->SetFromProperty(Prop, bSelf); });
			if (K == TEXT("adddelegate")) return Make<UK2Node_AddDelegate>(N, [&](UK2Node_AddDelegate* Node) { Node->SetFromProperty(Prop, bSelf); });
			if (K == TEXT("removedelegate")) return Make<UK2Node_RemoveDelegate>(N, [&](UK2Node_RemoveDelegate* Node) { Node->SetFromProperty(Prop, bSelf); });
			return Make<UK2Node_ClearDelegate>(N, [&](UK2Node_ClearDelegate* Node) { Node->SetFromProperty(Prop, bSelf); });
		}
		if (K == TEXT("createdelegate"))
		{
			UK2Node_CreateDelegate* C = Make<UK2Node_CreateDelegate>(N, [](UK2Node_CreateDelegate*) {});
			C->SetFunction(FName(*N.O(TEXT("func"))));
			return C;
		}
		if (K == TEXT("self"))
		{
			return Make<UK2Node_Self>(N, [](UK2Node_Self*) {});
		}
		// Spawn Actor from Class: its class (set first, with the other class values) gives it the exposed variables' pins
		// and the result's type
		if (K == TEXT("spawnactor"))
		{
			return Make<UK2Node_SpawnActorFromClass>(N, [](UK2Node_SpawnActorFromClass*) {});
		}
		// AI MoveTo. Its compiled events are named after the node (OnSuccess_<GetGuid>, FKismetCompilerContext::GetGuid: the
		// node guid's A, B, C and as D the CRC of the whole guid): the guid whose CRC is the D of the original's name
		if (K == TEXT("aimoveto"))
		{
			UK2Node_AIMoveTo* M = Make<UK2Node_AIMoveTo>(N, [](UK2Node_AIMoveTo*) {});
			FGuid Named;
			if (!FGuid::Parse(N.O(TEXT("guid")), Named))
			{
				Error(TEXT("AI MoveTo guid ") + N.O(TEXT("guid")));
				return M;
			}
			const uint32* T = FCrc::CRCTablesSB8[0];
			uint32 Index[4];
			uint32 C = ~Named.D;
			for (int32 k = 3; k >= 0; k--)
			{
				for (uint32 j = 0; j < 256; j++)
				{
					if ((T[j] >> 24) == (C >> 24))
					{
						Index[k] = j;
						C = (C ^ T[j]) << 8;
						break;
					}
				}
			}
			FGuid Guid = Named;
			uint32 Crc = ~0u;
			const uint8* Bytes = (const uint8*)&Guid;
			for (int32 i = 0; i < 12; i++)
			{
				Crc = (Crc >> 8) ^ T[(Crc & 0xFF) ^ Bytes[i]];
			}
			uint32 D = 0;
			for (int32 k = 0; k < 4; k++)
			{
				D |= ((Crc ^ Index[k]) & 0xFF) << (k * 8);
				Crc = (Crc >> 8) ^ T[Index[k]];
			}
			Guid.D = D;
			if (FCrc::MemCrc32(&Guid, sizeof(Guid)) != Named.D)
			{
				Error(TEXT("AI MoveTo guid not reproduced: ") + N.O(TEXT("guid")));
			}
			M->NodeGuid = Guid;
			return M;
		}
		// an anim getter of an asset player ("Time Remaining (ratio) (<asset>)"...: the anim instance's AnimGetter function,
		// called with the player's index, which the compiler wires from the node)
		if (K == TEXT("animgetter"))
		{
			UFunction* F = FindFunctionByPath(N.O(TEXT("func")));
			const int32 Player = FCString::Atoi(*N.O(TEXT("player")));
			UAnimGraphNode_Base* PlayerNode = AnimNodesByIndex && AnimNodesByIndex->IsValidIndex(Player) ? (*AnimNodesByIndex)[Player] : nullptr;
			if (!F || !PlayerNode)
			{
				Error(TEXT("anim getter ") + N.O(TEXT("func")) + TEXT(" of asset player ") + N.O(TEXT("player")) + TEXT(" not found"));
				return nullptr;
			}
			UClass* GetterClass = BP->ParentClass;
			while (GetterClass && !GetterClass->HasAnyClassFlags(CLASS_Native))
			{
				GetterClass = GetterClass->GetSuperClass();
			}
			UAnimationAsset* Asset = PlayerNode->GetAnimationAsset();
			return Make<UK2Node_AnimGetter>(N, [&](UK2Node_AnimGetter* Node)
			{
				// (what the getter's spawner sets, UK2Node_AnimGetter::PostSpawnNodeSetup)
				Node->SourceNode = PlayerNode;
				Node->SourceStateNode = nullptr;
				Node->GetterClass = GetterClass;
				Node->SourceAnimBlueprint = Cast<UAnimBlueprint>(BP);
				Node->SetFromFunction(F);
				Node->CachedTitle = FText::Format(FText::FromString(TEXT("{0} ({1})")), F->GetDisplayNameText(), FText::FromString(Asset ? Asset->GetName() : FString()));
				F->GetMetaData(TEXT("GetterContext")).ParseIntoArray(Node->Contexts, TEXT("|"), true);
			});
		}
		// level Blueprints: a reference to an actor of the level, and a Matinee controller (its name is the one the
		// Matinee actor calls its events by: <name>_<event>)
		ULevelScriptBlueprint* LSB = Cast<ULevelScriptBlueprint>(BP);
		ULevel* Level = LSB ? Cast<ULevel>(LSB->GetOuter()) : nullptr;
		if (K == TEXT("literal"))
		{
			AActor* Actor = Level ? FindObject<AActor>(Level, *N.O(TEXT("object"))) : nullptr;
			if (!Actor)
			{
				Error(TEXT("level actor not found: ") + N.O(TEXT("object")));
				return nullptr;
			}
			UK2Node_Literal* L = Make<UK2Node_Literal>(N, [](UK2Node_Literal*) {});
			if (L)
			{
				L->SetObjectRef(Actor);
			}
			return L;
		}
		if (K == TEXT("matinee"))
		{
			const FName Name(*N.O(TEXT("name")));
			AMatineeActor* Matinee = nullptr;
			for (AActor* A : Level ? Level->Actors : TArray<AActor*>())
			{
				AMatineeActor* M = Cast<AMatineeActor>(A);
				Matinee = Matinee ? Matinee : (M && M->MatineeControllerName == Name ? M : nullptr);
			}
			if (!Matinee)
			{
				Error(TEXT("no Matinee actor is controlled by ") + Name.ToString());
				return nullptr;
			}
			UK2Node_MatineeController* M = Make<UK2Node_MatineeController>(N, [Matinee](UK2Node_MatineeController* Node) { Node->MatineeActor = Matinee; });
			if (M && M->GetFName() != Name)
			{
				if (StaticFindObjectFast(nullptr, M->GetOuter(), Name))
				{
					Error(TEXT("the name is taken: ") + Name.ToString());
				}
				else
				{
					M->Rename(*Name.ToString(), nullptr, REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
				}
			}
			return M;
		}
		Error(TEXT("unsupported node kind ") + K);
		return nullptr;
	}

	UEdGraphPin* FGraphBuild::FindPin(UEdGraphNode* Node, const FString& Name, EEdGraphPinDirection Dir)
	{
		if (!Node)
		{
			return nullptr;
		}
		// (more targets of a call: self#2, ...)
		int32 Hash = INDEX_NONE;
		if (Name.FindChar(TEXT('#'), Hash))
		{
			return FindPin(Node, Name.Left(Hash), Dir);
		}
		if (Name == TEXT("@cast"))
		{
			UK2Node_DynamicCast* C = Cast<UK2Node_DynamicCast>(Node);
			return C ? C->GetCastResultPin() : nullptr;
		}
		if (Name == TEXT("@success"))
		{
			UK2Node_DynamicCast* C = Cast<UK2Node_DynamicCast>(Node);
			return C ? C->GetBoolSuccessPin() : nullptr;
		}
		if (UK2Node_DynamicCast* C = Cast<UK2Node_DynamicCast>(Node))
		{
			if ((Name == TEXT("Object") || Name == TEXT("Class")) && Dir == EGPD_Input) return C->GetCastSourcePin();
		}
		// (an object literal names its output after the object)
		if (UK2Node_Literal* L = Cast<UK2Node_Literal>(Node))
		{
			if (Name == TEXT("Value") && Dir == EGPD_Output) return L->GetValuePin();
		}
		// (UE 4.12 names a sequence's outputs then_0, then_1, ...)
		if (Name.StartsWith(TEXT("then ")) && Node->IsA<UK2Node_ExecutionSequence>())
		{
			return Node->FindPin(TEXT("then_") + Name.Mid(5));
		}
		// (a timeline's track pins carry the track names, which can have spaces where the bytecode's names have '_')
		if (Node->IsA<UK2Node_Timeline>())
		{
			for (UEdGraphPin* Q : Node->Pins)
			{
				if (Q->Direction == Dir && Q->PinName.Replace(TEXT(" "), TEXT("_")) == Name.Replace(TEXT(" "), TEXT("_")))
				{
					return Q;
				}
			}
		}
		if (Name.StartsWith(TEXT("case:")))
		{
			const FString V = Name.Mid(5);
			if (UK2Node_SwitchEnum* SE = Cast<UK2Node_SwitchEnum>(Node))
			{
				// the pin of the enum value (named after the entry)
				const int32 Index = SE->Enum ? SE->Enum->GetIndexByValue(FCString::Atoi(*V)) : INDEX_NONE;
				return Index != INDEX_NONE ? Node->FindPin(SE->Enum->GetEnumName(Index)) : nullptr;
			}
			return Node->FindPin(V);
		}
		UEdGraphPin* P = Node->FindPin(Name);
		if (P && P->Direction == Dir)
		{
			return P;
		}
		for (UEdGraphPin* Q : Node->Pins)
		{
			if (Q->PinName == Name && Q->Direction == Dir)
			{
				return Q;
			}
		}
		// the exec input (named Exec in some macros, execute in the others)
		if (Dir == EGPD_Input && (Name == TEXT("Exec") || Name == TEXT("execute")))
		{
			for (UEdGraphPin* Q : Node->Pins)
			{
				if (Q->Direction == EGPD_Input && Q->PinType.PinCategory == K2->PC_Exec)
				{
					return Q;
				}
			}
		}
		// a variable's value pin
		if (UK2Node_VariableGet* G = Cast<UK2Node_VariableGet>(Node))
		{
			if (Dir == EGPD_Output)
			{
				for (UEdGraphPin* Q : Node->Pins) if (Q->Direction == EGPD_Output && Q->PinType.PinCategory != K2->PC_Exec) return Q;
			}
		}
		return P;
	}

	void FGraphBuild::SetLiteral(UEdGraphPin* Pin, const FInDesc& In)
	{
		if (In.Kind == TEXT("none"))
		{
			return;
		}
		if (In.Kind == TEXT("text"))
		{
			K2->TrySetDefaultText(*Pin, FText::FromString(In.Lit));
			return;
		}
		const FString& Cat = Pin->PinType.PinCategory;
		const FString& V = In.Lit;
		if (Cat == K2->PC_Object || Cat == K2->PC_Class || Cat == K2->PC_Interface || Cat == K2->PC_Asset || Cat == K2->PC_AssetClass)
		{
			if (V.IsEmpty())
			{
				return;
			}
			UObject* O = (Cat == K2->PC_Class || Cat == K2->PC_AssetClass) ? (UObject*)FindOrLoad<UClass>(V) : FindOrLoad<UObject>(V);
			if (!O)
			{
				Error(TEXT("object not found for ") + Pin->PinName + TEXT(": ") + V);
				return;
			}
			K2->TrySetDefaultObject(*Pin, O);
			return;
		}
		if (Cat == K2->PC_Byte)
		{
			if (UEnum* E = Cast<UEnum>(Pin->PinType.PinSubCategoryObject.Get()))
			{
				int32 Index = V.IsNumeric() ? E->GetIndexByValue(FCString::Atoi(*V)) : E->FindEnumIndex(FName(*V));
				if (Index == INDEX_NONE)
				{
					Error(TEXT("enum value ") + V + TEXT(" not in ") + E->GetName());
					return;
				}
				K2->TrySetDefaultValue(*Pin, E->GetEnumName(Index));
				return;
			}
		}
		if (Cat == K2->PC_Struct)
		{
			UScriptStruct* S = Cast<UScriptStruct>(Pin->PinType.PinSubCategoryObject.Get());
			const FString SName = S ? S->GetName() : FString();
			// vectors and rotators as "x,y,z"
			if ((SName == TEXT("Vector") || SName == TEXT("Rotator")) && V.StartsWith(TEXT("(")))
			{
				TArray<FString> Parts;
				V.Mid(1, V.Len() - 2).ParseIntoArray(Parts, TEXT(","), true);
				FString Out;
				for (const FString& Part : Parts)
				{
					FString Key, Val;
					Part.Split(TEXT("="), &Key, &Val);
					Out += (Out.IsEmpty() ? TEXT("") : TEXT(",")) + Val;
				}
				K2->TrySetDefaultValue(*Pin, Out);
				return;
			}
		}
		K2->TrySetDefaultValue(*Pin, V);
		if (Pin->DefaultValue != V && Cat != K2->PC_Byte && Cat != K2->PC_Struct)
		{
			Warning(FString::Printf(TEXT("pin %s took '%s' as '%s'"), *Pin->PinName, *V, *Pin->DefaultValue));
		}
	}

	void FGraphBuild::Build()
	{
		for (const FNodeDesc& N : D->Nodes)
		{
			NodeDescs.Add(N.Id, &N);
			if (UEdGraphNode** Have = Existing.Find(N.Id))
			{
				Nodes.Add(N.Id, *Have);
			}
			else if (UEdGraphNode* Node = CreateNode(N))
			{
				Nodes.Add(N.Id, Node);
			}
		}
		// class values first: they can decide the type of an output (Get All Actors Of Class)
		TSet<const FInDesc*> Done;
		for (const FInDesc& In : D->Ins)
		{
			if (In.Kind != TEXT("lit") || !Nodes.Contains(In.Node))
			{
				continue;
			}
			UEdGraphPin* B = FindPin(Nodes.FindRef(In.Node), In.Pin, EGPD_Input);
			if (B && B->PinType.PinCategory == K2->PC_Class)
			{
				SetLiteral(B, In);
				Done.Add(&In);
			}
		}
		// then the data links (they settle wildcard pin types: the types flow from the typed pins into the wildcards, so the
		// inputs of loops and array functions go first, the inputs of Make Array last), the other values, the exec links
		TArray<const FInDesc*> Links;
		for (const FInDesc& In : D->Ins)
		{
			if (In.Kind == TEXT("link") && Nodes.Contains(In.Node) && Nodes.Contains(In.Src))
			{
				Links.Add(&In);
			}
		}
		auto Priority = [&](const FInDesc* In) -> int32
		{
			UEdGraphNode* Dst = Nodes.FindRef(In->Node);
			UEdGraphNode* Src = Nodes.FindRef(In->Src);
			if (Dst->IsA<UK2Node_MakeArray>()) return 4;
			// (into an array function: after what else the function is linked to, which gives it its type)
			if (Src->IsA<UK2Node_MakeArray>()) return Dst->IsA<UK2Node_CallArrayFunction>() ? 3 : 1;
			if (Dst->IsA<UK2Node_MacroInstance>() || (Dst->IsA<UK2Node_CallArrayFunction>() && In->Pin == TEXT("TargetArray"))) return 0;
			return 2;
		};
		Links.StableSort([&](const FInDesc& A, const FInDesc& B) { return Priority(&A) < Priority(&B); });
		for (int32 Round = 0; Round < 3 && Links.Num() > 0; Round++)
		{
			TArray<const FInDesc*> Failed;
			for (const FInDesc* In : Links)
			{
				UEdGraphNode* Dst = Nodes.FindRef(In->Node);
				UEdGraphNode* Src = Nodes.FindRef(In->Src);
				UEdGraphPin* A = FindPin(Src, In->SrcPin, EGPD_Output);
				UEdGraphPin* B = FindPin(Dst, In->Pin, EGPD_Input);
				if (!A || !B)
				{
					FString Pins;
					for (UEdGraphPin* P : (!A ? Src : Dst)->Pins) Pins += (Pins.IsEmpty() ? TEXT("") : TEXT(", ")) + P->PinName;
					Error(FString::Printf(TEXT("pin missing for %s.%s -> %s.%s (pins of %s: %s)"), *Src->GetName(), *In->SrcPin, *Dst->GetName(), *In->Pin,
						*(!A ? Src : Dst)->GetName(), *Pins));
					continue;
				}
				if (!K2->TryCreateConnection(A, B))
				{
					Failed.Add(In);
				}
			}
			if (Failed.Num() == Links.Num() || Round == 2)
			{
				for (const FInDesc* In : Failed)
				{
					UEdGraphNode* Dst = Nodes.FindRef(In->Node);
					UEdGraphNode* Src = Nodes.FindRef(In->Src);
					UEdGraphPin* A = FindPin(Src, In->SrcPin, EGPD_Output);
					UEdGraphPin* B = FindPin(Dst, In->Pin, EGPD_Input);
					const FPinConnectionResponse R = K2->CanCreateConnection(A, B);
					Error(FString::Printf(TEXT("cannot link %s.%s (%s) -> %s.%s (%s): %s"), *Src->GetName(), *In->SrcPin, *UEdGraphSchema_K2::TypeToText(A->PinType).ToString(),
						*Dst->GetName(), *In->Pin, *UEdGraphSchema_K2::TypeToText(B->PinType).ToString(), *R.Message.ToString()));
				}
				break;
			}
			Links = Failed;
		}
		for (const FInDesc& In : D->Ins)
		{
			if (In.Kind == TEXT("link") || Done.Contains(&In) || Handled.Contains(FString::Printf(TEXT("%d.%s"), In.Node, *In.Pin)))
			{
				continue;
			}
			UEdGraphNode** Dst = Nodes.Find(In.Node);
			if (!Dst)
			{
				continue;
			}
			UEdGraphPin* B = FindPin(*Dst, In.Pin, EGPD_Input);
			if (In.Kind == TEXT("self"))
			{
				// self on a target pin is the default; anywhere else it is a Self node
				if (!B || B->PinName == K2->PN_Self || B->bHidden || B->LinkedTo.Num() > 0)
				{
					continue;
				}
				FNodeDesc SD;
				SD.X = (*Dst)->NodePosX - 160;
				SD.Y = (*Dst)->NodePosY + 80;
				UK2Node_Self* Self = Make<UK2Node_Self>(SD, [](UK2Node_Self*) {});
				K2->TryCreateConnection(Self->FindPin(K2->PN_Self), B);
				continue;
			}
			if (!B)
			{
				Error(FString::Printf(TEXT("pin %s missing on %s"), *In.Pin, *(*Dst)->GetName()));
				continue;
			}
			if (B->LinkedTo.Num() == 0)
			{
				SetLiteral(B, In);
			}
		}
		for (const FExecDesc& E : D->Execs)
		{
			UEdGraphNode** Src = Nodes.Find(E.Node);
			UEdGraphNode** Dst = Nodes.Find(E.Dst);
			if (!Src || !Dst)
			{
				continue;
			}
			UEdGraphPin* A = FindPin(*Src, E.Pin, EGPD_Output);
			UEdGraphPin* B = FindPin(*Dst, E.DstPin, EGPD_Input);
			if (!A || !B)
			{
				FString Pins;
				for (UEdGraphPin* P : (!A ? *Src : *Dst)->Pins) Pins += (Pins.IsEmpty() ? TEXT("") : TEXT(", ")) + P->PinName;
				Error(FString::Printf(TEXT("exec pin missing for %s.%s -> %s.%s (pins: %s)"), *(*Src)->GetName(), *E.Pin, *(*Dst)->GetName(), *E.DstPin, *Pins));
				continue;
			}
			if (!K2->TryCreateConnection(A, B))
			{
				Error(FString::Printf(TEXT("cannot link exec %s.%s -> %s.%s"), *(*Src)->GetName(), *E.Pin, *(*Dst)->GetName(), *E.DstPin));
			}
		}
	}

	UEdGraph* FindFunctionGraph(UBlueprint* BP, const FString& Name)
	{
		for (UEdGraph* G : BP->FunctionGraphs)
		{
			if (G->GetName() == Name) return G;
		}
		for (FBPInterfaceDescription& I : BP->ImplementedInterfaces)
		{
			for (UEdGraph* G : I.Graphs)
			{
				if (G->GetName() == Name) return G;
			}
		}
		return nullptr;
	}
}

// ------------------------------------------------------------------------------------------------- signatures

void UHNImportCommandlet::BuildBlueprintSignatures(FHnxFile& Hnx, FHNBlueprintJob& Job)
{
	UBlueprint* BP = Job.Blueprint;
	if (GraphsFile.IsEmpty() || !BP || !LoadDescs(GraphsFile))
	{
		return;
	}
	const FBPDesc* Desc = GDescs.Find(Job.PackageName);
	if (!Desc)
	{
		return;
	}
	const UEdGraphSchema_K2* K2 = GetDefault<UEdGraphSchema_K2>();
	// the interfaces the class implements (their functions become graphs or events of the Blueprint)
	for (const FString& I : Desc->Interfaces)
	{
		UClass* Interface = FindOrLoad<UClass>(I);
		if (!Interface)
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s: interface %s not found"), *BP->GetName(), *I);
			Errors++;
			continue;
		}
		bool bHas = false;
		for (const FBPInterfaceDescription& D : BP->ImplementedInterfaces)
		{
			bHas |= D.Interface == Interface;
		}
		if (!bHas && !FBlueprintEditorUtils::ImplementNewInterface(BP, Interface->GetFName()))
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s: cannot implement %s"), *BP->GetName(), *I);
			Errors++;
		}
	}
	for (const FGraphDesc& G : Desc->Graphs)
	{
		// custom events: functions other Blueprints call
		if (G.Kind == TEXT("event"))
		{
			UEdGraph* EG = BP->UbergraphPages.Num() > 0 ? BP->UbergraphPages[0] : nullptr;
			for (const FNodeDesc& N : G.Nodes)
			{
				if (N.Kind != TEXT("customevent") || !EG)
				{
					continue;
				}
				// an anim notify's event in an anim Blueprint is a plain event node named after the notify (the editor's
				// anim notify event spawner)
				if (BP->IsA<UAnimBlueprint>() && N.O(TEXT("name")).StartsWith(TEXT("AnimNotify_")))
				{
					FGraphNodeCreator<UK2Node_Event> C(*EG);
					UK2Node_Event* E = C.CreateNode(false);
					E->CustomFunctionName = FName(*N.O(TEXT("name")));
					E->EventReference.SetExternalMember(E->CustomFunctionName, UAnimInstance::StaticClass());
					E->bOverrideFunction = false;
					E->NodePosX = N.X;
					E->NodePosY = N.Y;
					C.Finalize();
					continue;
				}
				FGraphNodeCreator<UK2Node_CustomEvent> C(*EG);
				UK2Node_CustomEvent* E = C.CreateNode(false);
				E->CustomFunctionName = FName(*N.O(TEXT("name")));
				const uint32 Flags = FParse::HexNumber(*N.O(TEXT("flags")).Mid(2));
				E->FunctionFlags |= Flags & (FUNC_Net | FUNC_NetReliable | FUNC_NetMulticast | FUNC_NetServer | FUNC_NetClient | FUNC_BlueprintAuthorityOnly | FUNC_BlueprintCosmetic);
				E->NodePosX = N.X;
				E->NodePosY = N.Y;
				C.Finalize();
				TArray<FString> Params;
				N.O(TEXT("params")).ParseIntoArray(Params, TEXT(";"), true);
				for (const FString& P : Params)
				{
					FString Name, Type;
					FEdGraphPinType T;
					if (P.Split(TEXT(":"), &Name, &Type) && PinTypeFromText(Type, T))
					{
						E->CreateUserDefinedPin(Name, T, EGPD_Output, false);
					}
					else
					{
						UE_LOG(LogHNGraphs, Error, TEXT("%s: custom event %s parameter %s"), *BP->GetName(), *N.O(TEXT("name")), *P);
						Errors++;
					}
				}
			}
		}

		// timelines: the template with its original values and curves, before any graph uses it
		for (const FNodeDesc& N : G.Nodes)
		{
			if (N.Kind != TEXT("timeline") || BP->FindTimelineTemplateByVariableName(FName(*N.O(TEXT("name")))) || FParse::Param(FCommandLine::Get(), TEXT("skiptimelines")))
			{
				continue;
			}
			UTimelineTemplate* T = FBlueprintEditorUtils::AddNewTimeline(BP, FName(*N.O(TEXT("name"))));
			const FString ClassPath = BP->GeneratedClass->GetPathName();
			const int32 Cooked = Hnx.FindIndex(ClassPath + TEXT(":") + N.O(TEXT("name")) + TEXT("_Template"));
			if (!T || !Cooked)
			{
				UE_LOG(LogHNGraphs, Error, TEXT("%s: timeline %s"), *BP->GetName(), *N.O(TEXT("name")));
				Errors++;
				continue;
			}
			// the curves the template refers to (subobjects of the generated class)
			const int32 CookedClass = Hnx.FindIndex(ClassPath);
			for (int32 c : Hnx.Children(CookedClass))
			{
				const FHnxObject* O = Hnx.Get(c);
				if (!O->ClassPath.StartsWith(TEXT("/Script/Engine.Curve")))
				{
					continue;
				}
				UClass* CurveClass = FindOrLoad<UClass>(O->ClassPath);
				if (CurveClass && !StaticFindObjectFast(UObject::StaticClass(), BP->GeneratedClass, FName(*O->Name)))
				{
					UObject* Curve = NewObject<UObject>(BP->GeneratedClass, CurveClass, FName(*O->Name), RF_Public);
					Hnx.SetResolved(c, Curve);
					Hnx.ApplyTags(c, Curve);
				}
			}
			Hnx.SetResolved(Cooked, T);
			Hnx.ApplyTags(Cooked, T);
		}

		if (G.Kind != TEXT("function"))
		{
			continue;
		}
		if (FindFunctionGraph(BP, G.Name))
		{
			continue;
		}
		UFunction* Sig = G.Signature.IsEmpty() ? nullptr : FindFunctionByPath(G.Signature);
		if (!G.Signature.IsEmpty() && !Sig)
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s: signature of %s not found (%s)"), *BP->GetName(), *G.Name, *G.Signature);
			Errors++;
			continue;
		}
		// (a Blueprint's function is found on its skeleton class while the Blueprints are built; the graphs name the
		// generated classes again before they are saved, see BuildBlueprints)
		UClass* SigOwner = Sig ? Sig->GetOwnerClass() : nullptr;
		if (SigOwner && SigOwner->HasAnyClassFlags(CLASS_Interface))
		{
			// an interface function: the graph comes with the interface
			UClass* Interface = SigOwner;
			if (UBlueprint* IBP = Cast<UBlueprint>(SigOwner->ClassGeneratedBy))
			{
				Interface = IBP->GeneratedClass;
			}
			bool bHas = false;
			for (const FBPInterfaceDescription& I : BP->ImplementedInterfaces)
			{
				bHas |= I.Interface == Interface;
			}
			if (!bHas)
			{
				FBlueprintEditorUtils::ImplementNewInterface(BP, Interface->GetFName());
			}
			if (!FindFunctionGraph(BP, G.Name))
			{
				UE_LOG(LogHNGraphs, Error, TEXT("%s: interface graph %s missing"), *BP->GetName(), *G.Name);
				Errors++;
			}
			continue;
		}
		UEdGraph* Graph = FBlueprintEditorUtils::CreateNewGraph(BP, FName(*G.Name), UEdGraph::StaticClass(), UEdGraphSchema_K2::StaticClass());
		if (Sig)
		{
			FBlueprintEditorUtils::AddFunctionGraph(BP, Graph, false, SigOwner);
			continue;
		}
		FBlueprintEditorUtils::AddFunctionGraph<UClass>(BP, Graph, true, nullptr);
		UK2Node_FunctionEntry* Entry = nullptr;
		for (UEdGraphNode* N : Graph->Nodes)
		{
			Entry = Entry ? Entry : Cast<UK2Node_FunctionEntry>(N);
		}
		if (!Entry)
		{
			continue;
		}
		const uint32 Kept = FUNC_BlueprintPure | FUNC_Const | FUNC_Public | FUNC_Protected | FUNC_Private | FUNC_BlueprintCosmetic |
			FUNC_BlueprintAuthorityOnly | FUNC_Exec | FUNC_Static;
		K2->AddExtraFunctionFlags(Graph, G.Flags & Kept);
		bool bOutputs = false;
		for (const TArray<FString>& P : G.Params)
		{
			FEdGraphPinType T;
			if (!PinTypeFromText(P[2], T))
			{
				UE_LOG(LogHNGraphs, Error, TEXT("%s.%s: parameter %s has an unsupported type %s"), *BP->GetName(), *G.Name, *P[1], *P[2]);
				Errors++;
				continue;
			}
			if (P[0] == TEXT("in"))
			{
				Entry->CreateUserDefinedPin(P[1], T, EGPD_Output, false);
			}
			else
			{
				bOutputs = true;
			}
		}
		if (bOutputs)
		{
			// the outputs live on the result node: one now, so that the skeleton class has them
			FGraphNodeCreator<UK2Node_FunctionResult> C(*Graph);
			UK2Node_FunctionResult* R = C.CreateNode(false);
			R->SignatureClass = Entry->SignatureClass;
			R->SignatureName = Entry->SignatureName;
			C.Finalize();
			for (const TArray<FString>& P : G.Params)
			{
				FEdGraphPinType T;
				if (P[0] == TEXT("out") && PinTypeFromText(P[2], T))
				{
					R->CreateUserDefinedPin(P[1], T, EGPD_Input, false);
				}
			}
			// linked to the entry, or the compiler prunes it as isolated (and the function loses its outputs)
			K2->TryCreateConnection(Entry->FindPin(K2->PN_Then), R->FindPin(K2->PN_Execute));
		}
		for (const TArray<FString>& L : G.Locals)
		{
			FEdGraphPinType T;
			if (PinTypeFromText(L[1], T))
			{
				FBlueprintEditorUtils::AddLocalVariable(BP, Graph, FName(*L[0]), T);
			}
			else
			{
				UE_LOG(LogHNGraphs, Error, TEXT("%s.%s: local %s has an unsupported type %s"), *BP->GetName(), *G.Name, *L[0], *L[1]);
				Errors++;
			}
		}
	}
	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
	// a Blueprint interface is complete with its signatures: compiled now, the classes implementing it get its functions
	if (BP->BlueprintType == BPTYPE_Interface)
	{
		FKismetEditorUtilities::CompileBlueprint(BP, false, true, false, nullptr);
	}
	// the skeleton must have the outputs of the Blueprint's functions now
	for (const FGraphDesc& G : Desc->Graphs)
	{
		if (G.Kind != TEXT("function") || !G.Signature.IsEmpty())
		{
			continue;
		}
		UFunction* F = BP->SkeletonGeneratedClass ? BP->SkeletonGeneratedClass->FindFunctionByName(FName(*G.Name)) : nullptr;
		for (const TArray<FString>& P : G.Params)
		{
			if (!F || !FindField<UProperty>(F, FName(*P[1])))
			{
				FString Have;
				if (F) for (TFieldIterator<UProperty> It(F); It; ++It) Have += It->GetName() + TEXT(" ");
				UE_LOG(LogHNGraphs, Warning, TEXT("%s: skeleton function %s lacks %s %s (has: %s; status %d)"), *BP->GetName(), *G.Name, *P[0], *P[1], *Have, (int32)BP->Status);
			}
		}
	}
}

// ------------------------------------------------------------------------------------------------- nodes

void UHNImportCommandlet::BuildBlueprintGraphs(FHnxFile& Hnx, FHNBlueprintJob& Job)
{
	UBlueprint* BP = Job.Blueprint;
	if (GraphsFile.IsEmpty() || !BP || !LoadDescs(GraphsFile))
	{
		return;
	}
	const FBPDesc* Desc = GDescs.Find(Job.PackageName);
	if (!Desc)
	{
		return;
	}
	int32 Built = 0;
	for (const FGraphDesc& G : Desc->Graphs)
	{
		UEdGraph* Graph = nullptr;
		if (G.Kind == TEXT("event"))
		{
			Graph = BP->UbergraphPages.Num() > 0 ? BP->UbergraphPages[0] : nullptr;
			if (!Graph)
			{
				Graph = FBlueprintEditorUtils::CreateNewGraph(BP, FName(TEXT("EventGraph")), UEdGraph::StaticClass(), UEdGraphSchema_K2::StaticClass());
				FBlueprintEditorUtils::AddUbergraphPage(BP, Graph);
			}
		}
		else if (G.Kind == TEXT("construction"))
		{
			Graph = FBlueprintEditorUtils::FindUserConstructionScript(BP);
		}
		else if (G.Kind == TEXT("function"))
		{
			Graph = FindFunctionGraph(BP, G.Name);
		}
		else
		{
			continue;   // anim graph pins: built with the anim graph
		}
		if (!Graph)
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s: no graph for %s %s"), *BP->GetName(), *G.Kind, *G.Name);
			Errors++;
			continue;
		}
		// start from the entry and the custom events made with the signatures; the result node made for the signature is
		// replaced by the original ones (kept when the original has none: functions of interfaces)
		bool bResults = false;
		for (const FNodeDesc& N : G.Nodes)
		{
			bResults |= N.Kind == TEXT("result");
		}
		TArray<UEdGraphNode*> Existing = Graph->Nodes;
		for (UEdGraphNode* N : Existing)
		{
			const UK2Node_Event* Ev = Cast<UK2Node_Event>(N);
			const bool bNotify = Ev && !Ev->bOverrideFunction && Ev->CustomFunctionName.ToString().StartsWith(TEXT("AnimNotify_"));
			if (N->IsA<UK2Node_FunctionEntry>() || N->IsA<UK2Node_CustomEvent>() || bNotify || (!bResults && N->IsA<UK2Node_FunctionResult>()))
			{
				continue;
			}
			FBlueprintEditorUtils::RemoveNode(BP, N, true);
		}
		FGraphBuild B(BP, Graph, &G, Errors, Hnx);
		B.Build();
		Built++;
	}
	UE_LOG(LogHNGraphs, Display, TEXT("%s: %d graphs from the bytecode"), *BP->GetName(), Built);
}

// ------------------------------------------------------------------------------------------------- event dispatchers

void UHNImportCommandlet::AddDispatcherParamsFromGraphs(FHNBlueprintJob& Job, FName Name)
{
	UBlueprint* BP = Job.Blueprint;
	if (GraphsFile.IsEmpty() || !BP || !LoadDescs(GraphsFile))
	{
		return;
	}
	const FBPDesc* Desc = GDescs.Find(Job.PackageName);
	const FString* Params = Desc ? Desc->Dispatchers.Find(Name.ToString()) : nullptr;
	if (!Params)
	{
		return;
	}
	UK2Node_FunctionEntry* Entry = nullptr;
	for (UEdGraph* G : BP->DelegateSignatureGraphs)
	{
		if (G->GetFName() != Name)
		{
			continue;
		}
		for (UEdGraphNode* N : G->Nodes)
		{
			Entry = Entry ? Entry : Cast<UK2Node_FunctionEntry>(N);
		}
	}
	if (!Entry || Entry->UserDefinedPins.Num() > 0)
	{
		return;
	}
	TArray<FString> List;
	Params->ParseIntoArray(List, TEXT(";"), true);
	for (const FString& P : List)
	{
		FString PName, Type;
		FEdGraphPinType T;
		if (P.Split(TEXT(":"), &PName, &Type) && PinTypeFromText(Type, T))
		{
			Entry->CreateUserDefinedPin(PName, T, EGPD_Output, false);
		}
		else
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s: event dispatcher %s parameter %s"), *BP->GetName(), *Name.ToString(), *P);
			Errors++;
		}
	}
}

// ------------------------------------------------------------------------------------------------- anim node pins

namespace
{
	const FGraphDesc* FindAnimPinsDesc(const FString& PackageName)
	{
		if (const FBPDesc* Desc = GDescs.Find(PackageName))
		{
			for (const FGraphDesc& G : Desc->Graphs)
			{
				if (G.Kind == TEXT("animgraph"))
				{
					return &G;
				}
			}
		}
		return nullptr;
	}

	// A call of an anim getter of an asset player (an AnimGetter function of the anim instance with an AssetPlayerIndex)
	bool IsAssetPlayerGetter(const FString& Func)
	{
		UFunction* F = FindFunctionByPath(Func);
		return F && F->HasMetaData(TEXT("AnimGetter")) && FindField<UProperty>(F, TEXT("AssetPlayerIndex"));
	}
}

// The anim node pins whose values the bytecode computes (they are shown as pins before anything is linked)
void UHNImportCommandlet::GetAnimPinsShown(FHNBlueprintJob& Job, const TMap<FString, UAnimGraphNode_Base*>& NodesByProperty, TMap<UAnimGraphNode_Base*, TSet<FName>>& Shown)
{
	const FGraphDesc* D = !GraphsFile.IsEmpty() && LoadDescs(GraphsFile) ? FindAnimPinsDesc(Job.PackageName) : nullptr;
	for (const FNodeDesc& N : D ? D->Nodes : TArray<FNodeDesc>())
	{
		UAnimGraphNode_Base* Target = N.Kind == TEXT("animpin") ? NodesByProperty.FindRef(N.O(TEXT("node"))) : nullptr;
		if (Target)
		{
			Shown.FindOrAdd(Target).Add(FName(*N.O(TEXT("member"))));
		}
	}
}

// The values the bytecode computes for anim node pins (the decoded description: an animpin per pin, with the value's
// expression): every expression goes into the graph of the anim node it feeds (made once per graph when graphs share
// it), a transition rule's calls of asset player getters as rule getter nodes
int32 UHNImportCommandlet::BuildAnimPins(FHnxFile& Hnx, FHNBlueprintJob& Job, const TMap<FString, UAnimGraphNode_Base*>& NodesByProperty, const TArray<UAnimGraphNode_Base*>& NodesByIndex)
{
	const FGraphDesc* D = !GraphsFile.IsEmpty() && LoadDescs(GraphsFile) ? FindAnimPinsDesc(Job.PackageName) : nullptr;
	if (!D)
	{
		return 0;
	}
	TMap<int32, const FNodeDesc*> ById;
	for (const FNodeDesc& N : D->Nodes)
	{
		ById.Add(N.Id, &N);
	}
	TMap<UEdGraph*, TArray<int32>> Members;
	TMap<int32, UAnimGraphNode_Base*> Targets;
	TMap<int32, int32> FirstPin;
	int32 Pins = 0;
	for (const FNodeDesc& N : D->Nodes)
	{
		if (N.Kind != TEXT("animpin"))
		{
			continue;
		}
		UAnimGraphNode_Base* Target = NodesByProperty.FindRef(N.O(TEXT("node")));
		if (!Target)
		{
			UE_LOG(LogHNGraphs, Error, TEXT("%s: no anim node %s for a computed pin"), *Job.AssetName, *N.O(TEXT("node")));
			Errors++;
			continue;
		}
		Targets.Add(N.Id, Target);
		TArray<int32>& M = Members.FindOrAdd(Target->GetGraph());
		TArray<int32> Stack;
		Stack.Add(N.Id);
		while (Stack.Num() > 0)
		{
			const int32 Id = Stack.Pop();
			if (M.Contains(Id))
			{
				continue;
			}
			M.Add(Id);
			if (!FirstPin.Contains(Id))
			{
				FirstPin.Add(Id, N.Id);
			}
			for (const FInDesc& In : D->Ins)
			{
				if (In.Node == Id && In.Kind == TEXT("link"))
				{
					Stack.Add(In.Src);
				}
			}
		}
		Pins++;
	}
	for (TPair<UEdGraph*, TArray<int32>>& G : Members)
	{
		TSet<int32> InGraph;
		for (int32 Id : G.Value)
		{
			InGraph.Add(Id);
		}
		FGraphDesc Sub;
		Sub.Kind = D->Kind;
		Sub.Name = D->Name;
		TSet<int32> Getters;
		for (const FNodeDesc& N : D->Nodes)
		{
			if (!InGraph.Contains(N.Id))
			{
				continue;
			}
			FNodeDesc C = N;
			if (N.Kind == TEXT("call") && IsAssetPlayerGetter(N.O(TEXT("func"))))
			{
				C.Kind = TEXT("animgetter");
				for (const FInDesc& In : D->Ins)
				{
					if (In.Node == N.Id && In.Pin == TEXT("AssetPlayerIndex") && In.Kind == TEXT("lit"))
					{
						C.Opt.Add(TEXT("player"), In.Lit);
					}
				}
				Getters.Add(N.Id);
			}
			Sub.Nodes.Add(C);
		}
		for (const FInDesc& In : D->Ins)
		{
			if (!InGraph.Contains(In.Node) || (Getters.Contains(In.Node) && In.Pin == TEXT("AssetPlayerIndex")))
			{
				continue;
			}
			FInDesc C = In;
			const FNodeDesc* N = ById.FindRef(In.Node);
			if (N && N->Kind == TEXT("animpin"))
			{
				C.Pin = N->O(TEXT("member"));
			}
			Sub.Ins.Add(C);
		}
		FGraphBuild B(Job.Blueprint, G.Key, &Sub, Errors, Hnx);
		B.AnimNodesByIndex = &NodesByIndex;
		for (const TPair<int32, UAnimGraphNode_Base*>& T : Targets)
		{
			if (InGraph.Contains(T.Key))
			{
				B.Existing.Add(T.Key, T.Value);
			}
		}
		B.Build();
		// each expression left of and below the anim node it feeds
		for (int32 Id : G.Value)
		{
			UEdGraphNode* Node = B.Nodes.FindRef(Id);
			const FNodeDesc* ND = ById.FindRef(Id);
			const FNodeDesc* PD = ById.FindRef(FirstPin.FindRef(Id));
			UAnimGraphNode_Base* T = Targets.FindRef(FirstPin.FindRef(Id));
			if (!Node || Targets.Contains(Id) || !ND || !PD || !T)
			{
				continue;
			}
			Node->NodePosX = T->NodePosX - 250 + (ND->X - PD->X);
			Node->NodePosY = T->NodePosY + 180 + (ND->Y - PD->Y);
		}
	}
	return Pins;
}