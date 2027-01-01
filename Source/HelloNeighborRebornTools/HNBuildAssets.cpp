// Not part of the original game. Sound cues of the game, rebuilt from the cooked data (HNX) with editor graphs; package
// and Blueprint helpers shared by the builders.

#include "HelloNeighborRebornTools.h"
#include "HNImportCommandlet.h"
#include "HnxFile.h"
#include "AssetRegistryModule.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundNode.h"
#include "SoundCueGraph/SoundCueGraph.h"
#include "SoundCueGraph/SoundCueGraphNode.h"
#include "SoundCueGraph/SoundCueGraphNode_Root.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/CompilerResultsLog.h"

DEFINE_LOG_CATEGORY_STATIC(LogHNBuild, Log, All);

// ------------------------------------------------------------------------------------------------- packages

UPackage* UHNImportCommandlet::NewAssetPackage(const FString& PackageName, const FString& AssetName)
{
	// Built from scratch every time: the package is created empty (an existing file is replaced when saving).
	// Anything already loaded under that name (a re-run in the same process) is moved out of the way first.
	UPackage* Package = CreatePackage(nullptr, *PackageName);
	TArray<UObject*> Existing;
	GetObjectsWithOuter(Package, Existing, false);
	for (UObject* Old : Existing)
	{
		Old->ClearFlags(RF_Standalone | RF_Public);
		Old->Rename(*MakeUniqueObjectName(GetTransientPackage(), Old->GetClass()).ToString(), GetTransientPackage(), REN_DontCreateRedirectors | REN_ForceNoResetLoaders | REN_NonTransactional);
	}
	return Package;
}

// ------------------------------------------------------------------------------------------------- sound cues

int32 UHNImportCommandlet::BuildSoundCues(FHnxFile& Hnx)
{
	int32 Built = 0;
	for (int32 i = 1; i <= Hnx.Objects.Num(); i++)
	{
		FHnxObject& CueObj = *Hnx.Get(i);
		if (CueObj.Kind != 1 || CueObj.Outer != 0 || CueObj.ClassPath != TEXT("/Script/Engine.SoundCue"))
		{
			continue;
		}
		FString PackageName, Dummy;
		CueObj.Path.Split(TEXT("."), &PackageName, &Dummy);
		UPackage* Package = NewAssetPackage(PackageName, CueObj.Name);
		USoundCue* Cue = NewObject<USoundCue>(Package, *CueObj.Name, RF_Public | RF_Standalone | RF_Transactional);
		Hnx.SetResolved(i, Cue);

		// nodes first (their child links point at each other), then their properties, then the graph nodes
		TArray<int32> NodeIdx = Hnx.Children(i);
		TArray<USoundNode*> Nodes;
		for (int32 n : NodeIdx)
		{
			FHnxObject& NodeObj = *Hnx.Get(n);
			UClass* NodeClass = FindObject<UClass>(nullptr, *NodeObj.ClassPath);
			if (!NodeClass || !NodeClass->IsChildOf(USoundNode::StaticClass()))
			{
				UE_LOG(LogHNBuild, Error, TEXT("%s: unknown sound node class %s"), *NodeObj.Path, *NodeObj.ClassPath);
				Errors++;
				continue;
			}
			USoundNode* Node = NewObject<USoundNode>(Cue, NodeClass, *NodeObj.Name, RF_Transactional);
			Hnx.SetResolved(n, Node);
			Nodes.Add(Node);
		}
		for (int32 k = 0; k < NodeIdx.Num(); k++)
		{
			if (USoundNode* Node = Cast<USoundNode>(Hnx.Get(NodeIdx[k])->Resolved))
			{
				Hnx.ApplyTags(NodeIdx[k], Node);
			}
		}
		Hnx.ApplyTags(i, Cue);
		for (USoundNode* Node : Nodes)
		{
			Cue->AllNodes.Add(Node);
			Cue->SetupSoundNode(Node, false);
		}
		Cue->LinkGraphNodesFromSoundNodes();

		// layout: the output on the right, each level of inputs 280 units further left
		TFunction<void(USoundNode*, int32, int32&)> Place = [&](USoundNode* Node, int32 Depth, int32& Row)
		{
			if (!Node || !Node->GraphNode)
			{
				return;
			}
			Node->GraphNode->NodePosX = -280 * Depth;
			Node->GraphNode->NodePosY = 120 * Row;
			bool bFirst = true;
			for (USoundNode* Child : Node->ChildNodes)
			{
				if (!bFirst)
				{
					Row++;
				}
				bFirst = false;
				Place(Child, Depth + 1, Row);
			}
		};
		int32 Row = 0;
		Place(Cue->FirstNode, 1, Row);

		Cue->PostEditChange();
		FAssetRegistryModule::AssetCreated(Cue);
		if (SaveAsset(Cue))
		{
			Built++;
			UE_LOG(LogHNBuild, Display, TEXT("Sound cue %s: %d nodes, duration %.3f"), *Cue->GetPathName(), Nodes.Num(), Cue->GetDuration());
		}
	}
	return Built;
}

bool UHNImportCommandlet::FinishBlueprint(UBlueprint* BP)
{
	FCompilerResultsLog Results;
	FKismetEditorUtilities::CompileBlueprint(BP, false, false, false, &Results);
	for (const TSharedRef<FTokenizedMessage>& Msg : Results.Messages)
	{
		if (Msg->GetSeverity() == EMessageSeverity::Error || Msg->GetSeverity() == EMessageSeverity::CriticalError)
		{
			UE_LOG(LogHNBuild, Error, TEXT("%s: %s"), *BP->GetName(), *Msg->ToText().ToString());
		}
		else if (Msg->GetSeverity() == EMessageSeverity::Warning || Msg->GetSeverity() == EMessageSeverity::PerformanceWarning)
		{
			UE_LOG(LogHNBuild, Warning, TEXT("%s: %s"), *BP->GetName(), *Msg->ToText().ToString());
		}
	}
	if (BP->Status != BS_UpToDate && BP->Status != BS_UpToDateWithWarnings)
	{
		UE_LOG(LogHNBuild, Error, TEXT("%s did not compile (status %d)"), *BP->GetPathName(), (int32)BP->Status);
		Errors++;
		return false;
	}
	FAssetRegistryModule::AssetCreated(BP);
	return SaveAsset(BP);
}

