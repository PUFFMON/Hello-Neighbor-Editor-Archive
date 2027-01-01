// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

using UnrealBuildTool;

public class HelloNeighborReborn : ModuleRules
{
	public HelloNeighborReborn(TargetInfo Target)
	{
		PublicIncludePaths.AddRange(new string[] { "HelloNeighborReborn" });

		bFasterWithoutUnity = true;
		MinFilesUsingPrecompiledHeaderOverride = 1;
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "UMG", "Slate", "SlateCore", "AIModule", "CableComponent",
			"ProceduralMeshComponent", "Json", "JsonUtilities", "GameplayTasks", "RHI", "RenderCore",
			"Landscape", "LevelSequence", "MovieScene", "Analytics", "AnalyticsBlueprintLibrary", "GoogleAnalytics"
		});

		if (UEBuildConfiguration.bBuildEditor)
		{
			PublicDependencyModuleNames.Add("UnrealEd");
		}
	}
}