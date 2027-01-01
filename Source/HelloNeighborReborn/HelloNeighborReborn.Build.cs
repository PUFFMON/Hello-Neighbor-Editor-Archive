// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

using UnrealBuildTool;

public class HelloNeighborReborn : ModuleRules
{
	public HelloNeighborReborn(TargetInfo Target)
	{
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "AIModule", "CableComponent", "UMG" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore", "Landscape", "RHI", "RenderCore" });

		PublicIncludePaths.Add("HelloNeighborReborn");
	}
}
