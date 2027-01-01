using UnrealBuildTool;
using System.Collections.Generic;
public class HelloNeighborRebornTarget : TargetRules
{
	public HelloNeighborRebornTarget(TargetInfo Target) { Type = TargetType.Game; }
	public override void SetupBinaries(TargetInfo Target, ref List<UEBuildBinaryConfiguration> OutBuildBinaryConfigurations, ref List<string> OutExtraModuleNames)
	{ OutExtraModuleNames.AddRange(new string[] { "HelloNeighborReborn" }); }
}
