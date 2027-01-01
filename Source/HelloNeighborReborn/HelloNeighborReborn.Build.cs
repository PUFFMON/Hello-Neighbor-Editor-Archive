using UnrealBuildTool;

public class HelloNeighborReborn : ModuleRules
{
	public HelloNeighborReborn(TargetInfo Target)
	{
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "AIModule", "UMG", "Slate", "SlateCore", "CableComponent", "RHI", "Landscape", "Analytics", "RenderCore", "ShaderCore" });
		if (UEBuildConfiguration.bBuildEditor) { PrivateDependencyModuleNames.AddRange(new string[] { "UnrealEd", "BlueprintGraph", "KismetCompiler", "GraphEditor", "Kismet", "ImageWrapper", "AssetRegistry", "RawMesh", "TargetPlatform" }); }
	}
}
