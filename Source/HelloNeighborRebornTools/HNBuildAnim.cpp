// Not part of the original game. The anim graphs of the game's anim Blueprints (/Game/Sosed/SosedAnimBlueprint,
// /Game/Player/BP_HumanAnim), rebuilt from their cooked classes:
//  - every anim node with its type, GUID and values (the class defaults hold them as AnimGraphNode_<Type>_<Guid>),
//  - the pose links between them (each pose link's LinkID is the position of the linked node's property in the class),
//  - the state machines with their states, transitions, notifies and rules (BakedStateMachines; the root, state, rule
//    and player indices count the node properties from the other end),
//  - cached poses (a cached pose user links to the node that saves the pose),
//  - the pins the compiler copies straight from variables (the copy records of the nodes' exposed value handlers: a
//    variable get, split when a member is copied, through a Not for a negated bool),
//  - the pins whose values the bytecode computes (ue4dec bp-graphs, built by BuildAnimPins in HNBuildGraphs.cpp).
// The nodes of each graph are created in the order the compiler numbered them, the states and transitions of each
// machine in their baked order, and each state's exits in their baked priority, so the compiled class numbers them the
// same way. The event graph is built from the bytecode like any other Blueprint's.

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "HNGraphBuilder.h"
#include "HNBlueprintJob.h"
#include "Animation/AnimBlueprint.h"
#include "Animation/AnimBlueprintGeneratedClass.h"
#include "Animation/AnimNodeBase.h"
#include "Animation/AnimStateMachineTypes.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet/KismetMathLibrary.h"
#include "AnimationGraph.h"
#include "AnimationStateMachineGraph.h"
#include "AnimationStateGraph.h"
#include "AnimationTransitionGraph.h"
#include "AnimGraphNode_Base.h"
#include "AnimGraphNode_Root.h"
#include "AnimGraphNode_StateMachine.h"
#include "AnimGraphNode_StateResult.h"
#include "AnimGraphNode_TransitionResult.h"
#include "AnimGraphNode_SaveCachedPose.h"
#include "AnimGraphNode_UseCachedPose.h"
#include "AnimStateNode.h"
#include "AnimStateEntryNode.h"
#include "AnimStateTransitionNode.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNAnim, Log, All);

namespace
{
	// AnimGraphNode_<Type>_<32 hex digits of the node's GUID>[<n>]: a number follows when another node had the same GUID
	// (a copy) and took the name first
	FGuid GuidOfProperty(const FString& PropertyName)
	{
		FGuid Guid;
		const int32 Us = PropertyName.Find(TEXT("_"), ESearchCase::CaseSensitive, ESearchDir::FromEnd);
		FGuid::Parse(PropertyName.Mid(Us + 1, 32), Guid);
		return Guid;
	}

	FString TypeOfProperty(const FString& PropertyName)
	{
		const int32 Us = PropertyName.Find(TEXT("_"), ESearchCase::CaseSensitive, ESearchDir::FromEnd);
		return PropertyName.Mid(14, Us - 14);
	}

	// The elements of a cooked array-of-structs property, read into Out (the struct found by name)
	template <typename T>
	bool ReadStructArray(FHnxFile& Hnx, int32 Index, const TCHAR* Name, const TCHAR* StructName, TArray<T>& Out)
	{
		UScriptStruct* Struct = FindObject<UScriptStruct>(ANY_PACKAGE, StructName);
		TArray<TPair<int32, int32>> Elements;
		if (!Struct || !Hnx.StructArrayElements(Index, Name, Elements))
		{
			return Struct != nullptr;
		}
		const FHnxObject* O = Hnx.Get(Index);
		for (const TPair<int32, int32>& E : Elements)
		{
			TArray<uint8> Tags;
			Tags.Append(O->Tags.GetData() + E.Key, E.Value - E.Key);
			T& Item = Out[Out.AddDefaulted()];
			if (!Hnx.ApplyStruct(Tags, Struct, &Item))
			{
				return false;
			}
		}
		return true;
	}

	// Pose links and exposed-input handlers of an anim node are compiler output: keep them at their defaults on the
	// graph node (the compiler fills them in on the generated class)
	void ResetCompilerFields(UScriptStruct* Struct, void* Data)
	{
		for (TFieldIterator<UProperty> It(Struct); It; ++It)
		{
			if (UStructProperty* Prop = Cast<UStructProperty>(*It))
			{
				void* Value = Prop->ContainerPtrToValuePtr<void>(Data);
				if (Prop->Struct->IsChildOf(FPoseLinkBase::StaticStruct()))
				{
					((FPoseLinkBase*)Value)->LinkID = INDEX_NONE;
				}
				else if (Prop->Struct == FExposedValueHandler::StaticStruct())
				{
					Prop->DestroyValue(Value);
					Prop->InitializeValue(Value);
				}
			}
			else if (UArrayProperty* Array = Cast<UArrayProperty>(*It))
			{
				UStructProperty* Inner = Cast<UStructProperty>(Array->Inner);
				if (Inner && Inner->Struct->IsChildOf(FPoseLinkBase::StaticStruct()))
				{
					FScriptArrayHelper Helper(Array, Array->ContainerPtrToValuePtr<void>(Data));
					for (int32 i = 0; i < Helper.Num(); i++)
					{
						((FPoseLinkBase*)Helper.GetRawPtr(i))->LinkID = INDEX_NONE;
					}
				}
			}
		}
	}

	// The pose inputs of an anim node (pin name -> LinkID) and the cached pose it uses (LinkToCachingNode)
	void CollectPoseLinks(UScriptStruct* Struct, void* Data, TArray<TPair<FString, int32>>& Out, int32& OutCacheLink)
	{
		for (TFieldIterator<UProperty> It(Struct); It; ++It)
		{
			if (UStructProperty* Prop = Cast<UStructProperty>(*It))
			{
				if (Prop->Struct->IsChildOf(FPoseLinkBase::StaticStruct()))
				{
					const int32 LinkID = Prop->ContainerPtrToValuePtr<FPoseLinkBase>(Data)->LinkID;
					if (Prop->GetFName() == FName(TEXT("LinkToCachingNode")))
					{
						OutCacheLink = LinkID;
					}
					else if (LinkID != INDEX_NONE)
					{
						Out.Add(TPairInitializer<FString, int32>(Prop->GetName(), LinkID));
					}
				}
			}
			else if (UArrayProperty* Array = Cast<UArrayProperty>(*It))
			{
				UStructProperty* Inner = Cast<UStructProperty>(Array->Inner);
				if (Inner && Inner->Struct->IsChildOf(FPoseLinkBase::StaticStruct()))
				{
					FScriptArrayHelper Helper(Array, Array->ContainerPtrToValuePtr<void>(Data));
					for (int32 i = 0; i < Helper.Num(); i++)
					{
						const int32 LinkID = ((FPoseLinkBase*)Helper.GetRawPtr(i))->LinkID;
						if (LinkID != INDEX_NONE)
						{
							Out.Add(TPairInitializer<FString, int32>(FString::Printf(TEXT("%s_%d"), *Array->GetName(), i), LinkID));
						}
					}
				}
			}
		}
	}

	UEdGraph* FindAnimGraph(UBlueprint* BP)
	{
		for (UEdGraph* Graph : BP->FunctionGraphs)
		{
			if (Graph->GetFName() == UEdGraphSchema_K2::GN_AnimGraph)
			{
				return Graph;
			}
		}
		return nullptr;
	}

	UEdGraphPin* OutputPinOf(UEdGraphNode* Node)
	{
		for (UEdGraphPin* P : Node->Pins)
		{
			if (P->Direction == EGPD_Output)
			{
				return P;
			}
		}
		return nullptr;
	}

	struct FAnimNodeInfo
	{
		FString Property;
		UClass* GraphClass;
		UAnimGraphNode_Base* Node;
		UEdGraph* Graph;
		TArray<TPair<FString, int32>> Links;
		int32 CacheLink;
		TArray<FExposedValueCopyRecord> Copies;
		int32 Depth;
		FAnimNodeInfo() : GraphClass(nullptr), Node(nullptr), Graph(nullptr), CacheLink(INDEX_NONE), Depth(0) {}
	};
}

// Gives a graph node the cooked values of its anim node and the original GUID (the compiled property is named after
// it); the pose links and copy records the cooked node had are returned, the compiler's fields reset
bool UHNImportCommandlet::SetupAnimNode(FHnxFile& Hnx, const FHnxObject& CDO, UAnimGraphNode_Base* Node, const FString& PropertyName,
	TArray<TPair<FString, int32>>* OutLinks, int32* OutCacheLink, TArray<FExposedValueCopyRecord>* OutCopies)
{
	Node->NodeGuid = GuidOfProperty(PropertyName);
	const FHnxStruct* S = CDO.FindStruct(PropertyName);
	UStructProperty* NodeProp = FindField<UStructProperty>(Node->GetClass(), TEXT("Node"));
	if (!S || !NodeProp)
	{
		UE_LOG(LogHNAnim, Error, TEXT("No cooked values for %s"), *PropertyName);
		Errors++;
		return false;
	}
	void* NodeData = NodeProp->ContainerPtrToValuePtr<void>(Node);
	if (!Hnx.ApplyStruct(S->Tags, NodeProp->Struct, NodeData))
	{
		UE_LOG(LogHNAnim, Error, TEXT("Cooked values of %s do not apply"), *PropertyName);
		Errors++;
		return false;
	}
	int32 CacheLink = INDEX_NONE;
	TArray<TPair<FString, int32>> Links;
	CollectPoseLinks(NodeProp->Struct, NodeData, Links, CacheLink);
	if (OutLinks)
	{
		*OutLinks = Links;
	}
	if (OutCacheLink)
	{
		*OutCacheLink = CacheLink;
	}
	if (OutCopies)
	{
		for (TFieldIterator<UStructProperty> It(NodeProp->Struct); It; ++It)
		{
			if (It->Struct == FExposedValueHandler::StaticStruct())
			{
				OutCopies->Append(It->ContainerPtrToValuePtr<FExposedValueHandler>(NodeData)->CopyRecords);
			}
		}
	}
	ResetCompilerFields(NodeProp->Struct, NodeData);
	return true;
}

void UHNImportCommandlet::BuildAnimGraph(FHnxFile& Hnx, FHNBlueprintJob& Job)
{
	UAnimBlueprint* BP = Cast<UAnimBlueprint>(Job.Blueprint);
	const FHnxObject* CDO = Hnx.Find(Job.PackageName + TEXT(".Default__") + Hnx.Get(Job.ClassIndex)->Name);
	UEdGraph* AnimGraph = BP ? FindAnimGraph(BP) : nullptr;
	if (!BP || !CDO || !AnimGraph)
	{
		UE_LOG(LogHNAnim, Error, TEXT("%s: anim Blueprint, class defaults or anim graph missing"), *Job.AssetName);
		Errors++;
		return;
	}
	TArray<UAnimGraphNode_Root*> Roots;
	AnimGraph->GetNodesOfClass(Roots);
	if (Roots.Num() != 1)
	{
		UE_LOG(LogHNAnim, Error, TEXT("%s: no result node in the anim graph"), *Job.AssetName);
		Errors++;
		return;
	}

	// the anim nodes in the order of the class's properties (what pose links count)
	TArray<FAnimNodeInfo> Nodes;
	for (int32 p : Job.Properties)
	{
		const FString& Name = Hnx.Get(p)->Name;
		if (!Name.StartsWith(TEXT("AnimGraphNode_")))
		{
			continue;
		}
		FAnimNodeInfo Info;
		Info.Property = Name;
		const FString Type = TypeOfProperty(Name);
		Info.GraphClass = FindObject<UClass>(ANY_PACKAGE, *(TEXT("AnimGraphNode_") + Type));
		if (!Info.GraphClass || !Info.GraphClass->IsChildOf(UAnimGraphNode_Base::StaticClass()))
		{
			UE_LOG(LogHNAnim, Error, TEXT("%s: no graph node class for %s"), *Job.AssetName, *Name);
			Errors++;
			return;
		}
		Nodes.Add(Info);
	}
	const int32 N = Nodes.Num();
	// the compiler's numbering (root, states, rules, asset players) counts from the other end
	auto FromIndex = [N](int32 Index) { return Index >= 0 && Index < N ? N - 1 - Index : INDEX_NONE; };

	// the state machines, the notifies they name and the root, as the class has them
	struct FBaked
	{
		TArray<FBakedAnimationStateMachine> BakedStateMachines;
		TArray<FAnimNotifyEvent> AnimNotifies;
		int32 RootAnimNodeIndex;
	};
	FBaked BakedData;
	FBaked* Baked = &BakedData;
	if (!ReadStructArray(Hnx, Job.ClassIndex, TEXT("BakedStateMachines"), TEXT("BakedAnimationStateMachine"), Baked->BakedStateMachines) ||
		!ReadStructArray(Hnx, Job.ClassIndex, TEXT("AnimNotifies"), TEXT("AnimNotifyEvent"), Baked->AnimNotifies))
	{
		UE_LOG(LogHNAnim, Error, TEXT("%s: the baked state machines cannot be read"), *Job.AssetName);
		Errors++;
		return;
	}
	{
		TArray<FHnxTag> Tags;
		Hnx.ParseTags(Hnx.Get(Job.ClassIndex)->Tags, 0, Hnx.Get(Job.ClassIndex)->Tags.Num(), Tags);
		const FHnxTag* RootTag = Hnx.FindTag(Tags, TEXT("RootAnimNodeIndex"));
		Baked->RootAnimNodeIndex = RootTag ? Hnx.Int32At(Hnx.Get(Job.ClassIndex)->Tags, RootTag->ValueOffset) : INDEX_NONE;
	}
	const int32 RootNode = FromIndex(Baked->RootAnimNodeIndex);
	if (RootNode == INDEX_NONE || Nodes[RootNode].GraphClass != UAnimGraphNode_Root::StaticClass())
	{
		UE_LOG(LogHNAnim, Error, TEXT("%s: the root node (index %d) is not a result node"), *Job.AssetName, Baked->RootAnimNodeIndex);
		Errors++;
		return;
	}

	// graphs: each node is created in the graph whose result node reaches it through pose links (the node saving a
	// cached pose: the anim graph), in the order the compiler numbered the nodes
	TArray<TPair<UEdGraph*, int32>> Pending;     // graph, its result node
	Nodes[RootNode].Node = Roots[0];
	Nodes[RootNode].Graph = AnimGraph;
	SetupAnimNode(Hnx, *CDO, Roots[0], Nodes[RootNode].Property, &Nodes[RootNode].Links, &Nodes[RootNode].CacheLink, &Nodes[RootNode].Copies);
	Pending.Add(TPairInitializer<UEdGraph*, int32>(AnimGraph, RootNode));
	int32 States = 0, Transitions = 0;
	UEdGraphSchema_K2 const* K2 = GetDefault<UEdGraphSchema_K2>();

	auto CreateIn = [&](int32 i, UEdGraph* Graph)
	{
		FAnimNodeInfo& Info = Nodes[i];
		// (what FGraphNodeCreator does, for a class known at run time)
		UAnimGraphNode_Base* Node = NewObject<UAnimGraphNode_Base>(Graph, Info.GraphClass, NAME_None, RF_Transactional);
		Graph->AddNode(Node, false, false);
		Node->CreateNewGuid();
		Node->PostPlacedNewNode();
		if (Node->Pins.Num() == 0)
		{
			Node->AllocateDefaultPins();
		}
		Info.Node = Node;
		Info.Graph = Graph;
		SetupAnimNode(Hnx, *CDO, Node, Info.Property, &Info.Links, &Info.CacheLink, &Info.Copies);
		Node->ReconstructNode();
	};

	while (Pending.Num() > 0)
	{
		UEdGraph* Graph = Pending[0].Key;
		const int32 Result = Pending[0].Value;
		Pending.RemoveAt(0);
		// the nodes the result reaches (depth = distance from the result, for the layout)
		TArray<int32> Members;
		TArray<int32> Queue;
		Queue.Add(Result);
		Nodes[Result].Depth = 0;
		TSet<int32> Seen;
		Seen.Add(Result);
		while (Queue.Num() > 0)
		{
			const int32 i = Queue[0];
			Queue.RemoveAt(0);
			if (i != Result)
			{
				Members.Add(i);
			}
			// (the links are known once the node has its values: the result node's already, the others when made)
			if (!Nodes[i].Node)
			{
				CreateIn(i, Graph);
			}
			for (const TPair<FString, int32>& L : Nodes[i].Links)
			{
				const int32 j = L.Value;
				if (j < 0 || j >= N)
				{
					UE_LOG(LogHNAnim, Error, TEXT("%s: %s links to node %d of %d"), *Job.AssetName, *Nodes[i].Property, j, N);
					Errors++;
					continue;
				}
				if (!Seen.Contains(j))
				{
					Seen.Add(j);
					Nodes[j].Depth = Nodes[i].Depth + 1;
					Queue.Add(j);
				}
			}
		}
		// (the result node was made with the graph; the others were made as they were reached: put them in the
		// compiler's order, the reverse of the property order)
		Members.Sort([](int32 A, int32 B) { return A > B; });
		for (int32 i : Members)
		{
			Graph->Nodes.Remove(Nodes[i].Node);
			Graph->Nodes.Add(Nodes[i].Node);
		}
		int32 Row = 0;
		TMap<int32, int32> RowOfDepth;
		for (int32 i : Members)
		{
			int32& R = RowOfDepth.FindOrAdd(Nodes[i].Depth);
			Nodes[i].Node->NodePosX = Nodes[Result].Node->NodePosX - 400 * Nodes[i].Depth;
			Nodes[i].Node->NodePosY = Nodes[Result].Node->NodePosY + 220 * R;
			R++;
		}

		// cached poses: the saving node goes to the anim graph
		for (int32 i : Members)
		{
			const int32 c = Nodes[i].CacheLink;
			if (c == INDEX_NONE)
			{
				continue;
			}
			if (c < 0 || c >= N || !Nodes[c].GraphClass->IsChildOf(UAnimGraphNode_SaveCachedPose::StaticClass()))
			{
				UE_LOG(LogHNAnim, Error, TEXT("%s: %s uses node %d, which saves no pose"), *Job.AssetName, *Nodes[i].Property, c);
				Errors++;
				continue;
			}
			if (!Nodes[c].Node)
			{
				CreateIn(c, AnimGraph);
				UAnimGraphNode_SaveCachedPose* Save = CastChecked<UAnimGraphNode_SaveCachedPose>(Nodes[c].Node);
				// (the name the node saved the pose under: UE 4.13 keeps it in the compiled node)
				Save->CacheName = Save->Node.CachePoseName.IsNone() ? FString(TEXT("SavedPose")) : Save->Node.CachePoseName.ToString();
				Save->NodePosX = Roots[0]->NodePosX;
				Save->NodePosY = Roots[0]->NodePosY + 600;
				Pending.Add(TPairInitializer<UEdGraph*, int32>(AnimGraph, c));
			}
			CastChecked<UAnimGraphNode_UseCachedPose>(Nodes[i].Node)->SaveCachedPoseNode = CastChecked<UAnimGraphNode_SaveCachedPose>(Nodes[c].Node);
		}

		// state machines: states, transitions, their graphs
		for (int32 i : Members)
		{
			UAnimGraphNode_StateMachine* MachineNode = Cast<UAnimGraphNode_StateMachine>(Nodes[i].Node);
			if (!MachineNode)
			{
				continue;
			}
			const int32 m = MachineNode->Node.StateMachineIndexInClass;
			if (!Baked->BakedStateMachines.IsValidIndex(m))
			{
				UE_LOG(LogHNAnim, Error, TEXT("%s: %s has no baked state machine %d"), *Job.AssetName, *Nodes[i].Property, m);
				Errors++;
				continue;
			}
			const FBakedAnimationStateMachine& Machine = Baked->BakedStateMachines[m];
			UAnimationStateMachineGraph* MachineGraph = CastChecked<UAnimationStateMachineGraph>(MachineNode->EditorStateMachineGraph);
			FBlueprintEditorUtils::RenameGraph(MachineGraph, Machine.MachineName.ToString());
			if (Machine.InitialState != 0)
			{
				// (the entry's state is numbered first: another initial state would need another node order)
				UE_LOG(LogHNAnim, Error, TEXT("%s: state machine %s starts in state %d"), *Job.AssetName, *Machine.MachineName.ToString(), Machine.InitialState);
				Errors++;
			}
			// states in their baked order
			TArray<UAnimStateNode*> StateNodes;
			for (int32 s = 0; s < Machine.States.Num(); s++)
			{
				const FBakedAnimationState& State = Machine.States[s];
				if (State.bIsAConduit)
				{
					UE_LOG(LogHNAnim, Error, TEXT("%s: conduits are not supported (%s)"), *Job.AssetName, *State.StateName.ToString());
					Errors++;
				}
				FGraphNodeCreator<UAnimStateNode> Creator(*MachineGraph);
				UAnimStateNode* StateNode = Creator.CreateNode(false);
				StateNode->NodePosX = 200 + 350 * (s % 4);
				StateNode->NodePosY = 250 * (s / 4);
				Creator.Finalize();
				FBlueprintEditorUtils::RenameGraph(StateNode->BoundGraph, State.StateName.ToString());
				if (Baked->AnimNotifies.IsValidIndex(State.StartNotify)) StateNode->StateEntered = Baked->AnimNotifies[State.StartNotify];
				if (Baked->AnimNotifies.IsValidIndex(State.EndNotify)) StateNode->StateLeft = Baked->AnimNotifies[State.EndNotify];
				if (Baked->AnimNotifies.IsValidIndex(State.FullyBlendedNotify)) StateNode->StateFullyBlended = Baked->AnimNotifies[State.FullyBlendedNotify];
				StateNode->bAlwaysResetOnEntry = State.bAlwaysResetOnEntry;
				StateNodes.Add(StateNode);
				States++;
				// the state's result node and what it reaches
				const int32 r = FromIndex(State.StateRootNodeIndex);
				UAnimGraphNode_StateResult* ResultNode = CastChecked<UAnimationStateGraph>(StateNode->BoundGraph)->GetResultNode();
				if (r == INDEX_NONE || Nodes[r].GraphClass != UAnimGraphNode_StateResult::StaticClass() || !ResultNode)
				{
					UE_LOG(LogHNAnim, Error, TEXT("%s: state %s has no result node (%d)"), *Job.AssetName, *State.StateName.ToString(), State.StateRootNodeIndex);
					Errors++;
					continue;
				}
				Nodes[r].Node = ResultNode;
				Nodes[r].Graph = StateNode->BoundGraph;
				SetupAnimNode(Hnx, *CDO, ResultNode, Nodes[r].Property, &Nodes[r].Links, &Nodes[r].CacheLink, &Nodes[r].Copies);
				Pending.Add(TPairInitializer<UEdGraph*, int32>(StateNode->BoundGraph, r));
			}
			if (StateNodes.IsValidIndex(Machine.InitialState))
			{
				FHNGraphBuilder E(BP, MachineGraph, Errors);
				E.Link(OutputPinOf(MachineGraph->EntryNode), StateNodes[Machine.InitialState]->GetInputPin());
			}
			// transitions in their baked order, connected from each state in the order of its exits (their priority)
			TArray<UAnimStateTransitionNode*> TransitionNodes;
			for (int32 t = 0; t < Machine.Transitions.Num(); t++)
			{
				const FAnimationTransitionBetweenStates& T = Machine.Transitions[t];
				FGraphNodeCreator<UAnimStateTransitionNode> Creator(*MachineGraph);
				UAnimStateTransitionNode* TransitionNode = Creator.CreateNode(false);
				Creator.Finalize();
				TransitionNode->CrossfadeDuration = T.CrossfadeDuration;
				TransitionNode->BlendMode = T.BlendMode;
				TransitionNode->CustomBlendCurve = T.CustomCurve;
				TransitionNode->BlendProfile = T.BlendProfile;
				TransitionNode->LogicType = T.LogicType;
				if (Baked->AnimNotifies.IsValidIndex(T.StartNotify)) TransitionNode->TransitionStart = Baked->AnimNotifies[T.StartNotify];
				if (Baked->AnimNotifies.IsValidIndex(T.EndNotify)) TransitionNode->TransitionEnd = Baked->AnimNotifies[T.EndNotify];
				if (Baked->AnimNotifies.IsValidIndex(T.InterruptNotify)) TransitionNode->TransitionInterrupt = Baked->AnimNotifies[T.InterruptNotify];
				TransitionNodes.Add(TransitionNode);
				Transitions++;
			}
			TArray<bool> Connected;
			Connected.AddZeroed(TransitionNodes.Num());
			for (int32 s = 0; s < Machine.States.Num() && s < StateNodes.Num(); s++)
			{
				for (const FBakedStateExitTransition& Exit : Machine.States[s].Transitions)
				{
					if (!TransitionNodes.IsValidIndex(Exit.TransitionIndex) || !Exit.bDesiredTransitionReturnValue || Exit.CustomResultNodeIndex != INDEX_NONE || Exit.PoseEvaluatorLinks.Num() > 0)
					{
						UE_LOG(LogHNAnim, Error, TEXT("%s: unsupported exit %d of state %s"), *Job.AssetName, Exit.TransitionIndex, *Machine.States[s].StateName.ToString());
						Errors++;
						continue;
					}
					const FAnimationTransitionBetweenStates& T = Machine.Transitions[Exit.TransitionIndex];
					UAnimStateTransitionNode* TransitionNode = TransitionNodes[Exit.TransitionIndex];
					if (T.PreviousState != s || !StateNodes.IsValidIndex(T.NextState) || Connected[Exit.TransitionIndex])
					{
						UE_LOG(LogHNAnim, Error, TEXT("%s: transition %d does not leave state %s"), *Job.AssetName, Exit.TransitionIndex, *Machine.States[s].StateName.ToString());
						Errors++;
						continue;
					}
					TransitionNode->CreateConnections(StateNodes[s], StateNodes[T.NextState]);
					TransitionNode->bAutomaticRuleBasedOnSequencePlayerInState = Exit.bAutomaticRemainingTimeRule;
					TransitionNode->NodePosX = (StateNodes[s]->NodePosX + StateNodes[T.NextState]->NodePosX) / 2;
					TransitionNode->NodePosY = (StateNodes[s]->NodePosY + StateNodes[T.NextState]->NodePosY) / 2 + 60;
					Connected[Exit.TransitionIndex] = true;
					// the rule's result node
					const int32 r = FromIndex(Exit.CanTakeDelegateIndex);
					UAnimGraphNode_TransitionResult* ResultNode = CastChecked<UAnimationTransitionGraph>(TransitionNode->BoundGraph)->GetResultNode();
					if (r == INDEX_NONE || Nodes[r].GraphClass != UAnimGraphNode_TransitionResult::StaticClass() || !ResultNode)
					{
						UE_LOG(LogHNAnim, Error, TEXT("%s: transition %d has no rule result (%d)"), *Job.AssetName, Exit.TransitionIndex, Exit.CanTakeDelegateIndex);
						Errors++;
						continue;
					}
					Nodes[r].Node = ResultNode;
					Nodes[r].Graph = TransitionNode->BoundGraph;
					SetupAnimNode(Hnx, *CDO, ResultNode, Nodes[r].Property, &Nodes[r].Links, &Nodes[r].CacheLink, &Nodes[r].Copies);
					Pending.Add(TPairInitializer<UEdGraph*, int32>(TransitionNode->BoundGraph, r));
				}
			}
			for (int32 t = 0; t < Connected.Num(); t++)
			{
				if (!Connected[t])
				{
					UE_LOG(LogHNAnim, Error, TEXT("%s: transition %d of %s is no state's exit"), *Job.AssetName, t, *Machine.MachineName.ToString());
					Errors++;
				}
			}
		}
	}

	// every node in a graph?
	for (int32 i = 0; i < N; i++)
	{
		if (!Nodes[i].Node)
		{
			UE_LOG(LogHNAnim, Error, TEXT("%s: %s is in no graph (nothing links to it)"), *Job.AssetName, *Nodes[i].Property);
			Errors++;
		}
	}

	// the pins that get values: the ones the copy records name, the ones the bytecode computes
	TMap<FString, UAnimGraphNode_Base*> ByProperty;
	TArray<UAnimGraphNode_Base*> ByIndex;
	for (int32 i = 0; i < N; i++)
	{
		ByProperty.Add(Nodes[i].Property, Nodes[i].Node);
	}
	for (int32 a = 0; a < N; a++)
	{
		ByIndex.Add(Nodes[N - 1 - a].Node);
	}
	TMap<UAnimGraphNode_Base*, TSet<FName>> Shown;
	for (int32 i = 0; i < N; i++)
	{
		for (const FExposedValueCopyRecord& C : Nodes[i].Copies)
		{
			if (C.DestProperty && Nodes[i].Node)
			{
				Shown.FindOrAdd(Nodes[i].Node).Add(C.DestProperty->GetFName());
			}
		}
	}
	GetAnimPinsShown(Job, ByProperty, Shown);
	for (TPair<UAnimGraphNode_Base*, TSet<FName>>& S : Shown)
	{
		bool bChanged = false;
		for (FOptionalPinFromProperty& Opt : S.Key->ShowPinForProperties)
		{
			if (S.Value.Contains(Opt.PropertyName) && !Opt.bShowPin)
			{
				Opt.bShowPin = true;
				bChanged = true;
			}
		}
		if (bChanged)
		{
			// (showing an asset's pin clears the node's asset in 4.13; the original's nodes keep it, the compiled defaults have
			// it: the Idle of the player's Blueprint under the pins that set the sequence)
			UStructProperty* NodeProp = FindField<UStructProperty>(S.Key->GetClass(), TEXT("Node"));
			void* NodeData = NodeProp ? NodeProp->ContainerPtrToValuePtr<void>(S.Key) : nullptr;
			TMap<UObjectPropertyBase*, UObject*> Assets;
			for (TFieldIterator<UObjectPropertyBase> It(NodeProp ? NodeProp->Struct : nullptr); It && NodeData; ++It)
			{
				if (S.Value.Contains(It->GetFName()))
				{
					Assets.Add(*It, It->GetObjectPropertyValue_InContainer(NodeData));
				}
			}
			S.Key->ReconstructNode();
			for (const TPair<UObjectPropertyBase*, UObject*>& A : Assets)
			{
				A.Key->SetObjectPropertyValue_InContainer(NodeData, A.Value);
			}
		}
	}

	// pose links
	for (int32 i = 0; i < N; i++)
	{
		if (!Nodes[i].Node)
		{
			continue;
		}
		FHNGraphBuilder G(BP, Nodes[i].Graph, Errors);
		for (const TPair<FString, int32>& L : Nodes[i].Links)
		{
			UAnimGraphNode_Base* From = Nodes.IsValidIndex(L.Value) ? Nodes[L.Value].Node : nullptr;
			if (!From)
			{
				continue;
			}
			if (From->GetGraph() != Nodes[i].Graph)
			{
				UE_LOG(LogHNAnim, Error, TEXT("%s: %s links to %s in another graph"), *Job.AssetName, *Nodes[i].Property, *Nodes[L.Value].Property);
				Errors++;
				continue;
			}
			G.Link(FHNGraphBuilder::PosePin(From, EGPD_Output), G.Pin(Nodes[i].Node, L.Key));
		}
	}

	// copy records: the variable (split for a member), through a Not when negated
	int32 Copies = 0;
	for (int32 i = 0; i < N; i++)
	{
		for (const FExposedValueCopyRecord& C : Nodes[i].Copies)
		{
			UAnimGraphNode_Base* Target = Nodes[i].Node;
			if (!Target || !C.DestProperty)
			{
				continue;
			}
			const FString PinName = C.DestProperty->IsA<UArrayProperty>() ? FString::Printf(TEXT("%s_%d"), *C.DestProperty->GetName(), C.DestArrayIndex) : C.DestProperty->GetName();
			FHNGraphBuilder G(BP, Nodes[i].Graph, Errors);
			const int32 X = Target->NodePosX - 260, Y = Target->NodePosY + 160 + 70 * (Copies % 3);
			UK2Node_VariableGet* Get = G.Get(C.SourcePropertyName, X - (C.PostCopyOperation == EPostCopyOperation::LogicalNegateBool ? 220 : 0), Y);
			UEdGraphPin* Source = Get ? Get->GetValuePin() : nullptr;
			if (Source && C.SourceSubPropertyName != NAME_None)
			{
				K2->SplitPin(Source);
				Source = Get->FindPin(Source->PinName + TEXT("_") + C.SourceSubPropertyName.ToString());
			}
			if (C.PostCopyOperation == EPostCopyOperation::LogicalNegateBool)
			{
				UK2Node_CallFunction* Not = G.Call(UKismetMathLibrary::StaticClass(), TEXT("Not_PreBool"), X, Y);
				G.Link(Source, G.Pin(Not, TEXT("A")));
				Source = FHNGraphBuilder::Result(Not);
			}
			G.Link(Source, G.Pin(Target, PinName));
			Copies++;
		}
	}

	// the bytecode's pin values (and the transition rules' getters)
	const int32 Computed = BuildAnimPins(Hnx, Job, ByProperty, ByIndex);

	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
	UE_LOG(LogHNAnim, Display, TEXT("%s: anim graph with %d anim nodes, %d state machines (%d states, %d transitions), %d pins copied from variables, %d computed"),
		*Job.AssetName, N, Baked->BakedStateMachines.Num(), States, Transitions, Copies, Computed);
}
