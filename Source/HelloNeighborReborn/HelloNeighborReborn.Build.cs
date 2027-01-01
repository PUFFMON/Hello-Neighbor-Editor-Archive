using UnrealBuildTool;

public class HelloNeighborReborn : ModuleRules
{
	public HelloNeighborReborn(TargetInfo Target)
	{
		// the modules the original lists in HelloNeighborReborn.uproject (AdditionalDependencies), plus the basics; RHI:
		// GMaxRHIFeatureLevel (ARifleScoreboard draws with an FCanvas); Landscape: ALandscape (the Neighbor's footsteps);
		// Analytics: the game mode's session
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "AIModule", "UMG", "Slate", "SlateCore", "CableComponent", "RHI", "Landscape", "Analytics" });
	}
}
