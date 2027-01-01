using UnrealBuildTool;

public class GoogleAnalytics : ModuleRules
{
	public GoogleAnalytics(TargetInfo Target)
	{
		PublicIncludePaths.Add("GoogleAnalytics/Public");
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Analytics" });
	}
}