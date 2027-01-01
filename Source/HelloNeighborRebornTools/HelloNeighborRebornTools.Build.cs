// Not part of the original game. Editor-only tools module: the HNImport commandlet that rebuilds the game's editor-side
// assets from the converted game data (load checks and re-saves of converted packages, sound cues, Blueprints, anim
// Blueprints, maps). Never part of a game build.

using UnrealBuildTool;

public class HelloNeighborRebornTools : ModuleRules
{
	public HelloNeighborRebornTools(TargetInfo Target)
	{
		PrivateDependencyModuleNames.AddRange(new string[] {
			"Core", "CoreUObject", "Engine", "InputCore", "UnrealEd", "AssetRegistry", "AssetTools",
			"BlueprintGraph", "Kismet", "KismetCompiler", "GraphEditor", "AnimGraph", "AIModule", "UMG", "UMGEditor",
			"Slate", "SlateCore", "RenderCore", "RHI", "MovieScene", "MovieSceneTracks", "Landscape", "Foliage", "TargetPlatform", "EngineSettings", "HelloNeighborReborn"
		});
	}
}
