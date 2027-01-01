using UnrealBuildTool;
using System.Collections.Generic;

public class HelloNeighborRebornEditorTarget : TargetRules
{
	public HelloNeighborRebornEditorTarget(TargetInfo Target)
	{
		Type = TargetType.Editor;
	}

	public override void SetupBinaries(
		TargetInfo Target,
		ref List<UEBuildBinaryConfiguration> OutBuildBinaryConfigurations,
		ref List<string> OutExtraModuleNames
		)
	{
		OutExtraModuleNames.Add("HelloNeighborReborn");
		OutExtraModuleNames.Add("HelloNeighborRebornTools"); // not in the original: editor tools of the rebuild
	}
}
