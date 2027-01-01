// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

using UnrealBuildTool;
using System.Collections.Generic;

public class HelloNeighborRebornEditorTarget : TargetRules
{
	public HelloNeighborRebornEditorTarget(TargetInfo Target)
	{
		Type = TargetType.Editor;

		// Later updates of Visual Studio 2015 reject the precompiled headers of UE 4.10 (error C4599).
		BuildConfiguration.bUsePCHFiles = false;
	}

	public override void SetupBinaries(
		TargetInfo Target,
		ref List<UEBuildBinaryConfiguration> OutBuildBinaryConfigurations,
		ref List<string> OutExtraModuleNames
		)
	{
		OutExtraModuleNames.AddRange(new string[] { "HelloNeighborReborn" });
	}
}
