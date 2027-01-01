// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

using System.Collections.Generic;
using UnrealBuildTool;

public class HelloNeighborRebornEditorTarget : TargetRules
{
	public HelloNeighborRebornEditorTarget(TargetInfo Target)
	{
		Type = TargetType.Editor;
		HelloNeighborRebornTarget.UseOlderWindowsHeaders();
	}

	public override void SetupBinaries(TargetInfo Target, ref List<UEBuildBinaryConfiguration> OutBuildBinaryConfigurations, ref List<string> OutExtraModuleNames)
	{
		OutExtraModuleNames.Add("HelloNeighborReborn");
	}
}