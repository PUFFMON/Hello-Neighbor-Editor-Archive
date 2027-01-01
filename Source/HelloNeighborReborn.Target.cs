// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

using System;
using System.IO;
using System.Collections.Generic;
using UnrealBuildTool;

public class HelloNeighborRebornTarget : TargetRules
{
	public HelloNeighborRebornTarget(TargetInfo Target)
	{
		Type = TargetType.Game;
		UseOlderWindowsHeaders();
	}

	public override void SetupBinaries(TargetInfo Target, ref List<UEBuildBinaryConfiguration> OutBuildBinaryConfigurations, ref List<string> OutExtraModuleNames)
	{
		OutExtraModuleNames.Add("HelloNeighborReborn");
	}

	// Unreal 4.15 takes the newest Windows 10 SDK on the PC, but Visual Studio 2015 cannot compile the C headers of the
	// newest ones (error C3861: _mm_loadu_si64). When such an SDK is installed, this puts the headers of an older one first.
	public static void UseOlderWindowsHeaders()
	{
		string Include = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86), "Windows Kits", "10", "include");
		if (!Directory.Exists(Include)) return;
		Version Limit = new Version(10, 0, 19041, 0), Best = null, Newest = null;
		foreach (string Dir in Directory.GetDirectories(Include))
		{
			Version Found;
			if (!Version.TryParse(Path.GetFileName(Dir), out Found) || !File.Exists(Path.Combine(Dir, "ucrt", "corecrt.h"))) continue;
			if (Newest == null || Found > Newest) Newest = Found;
			if (Found <= Limit && (Best == null || Found > Best)) Best = Found;
		}
		if (Best == null || Newest <= Limit) return;
		string Old = Environment.GetEnvironmentVariable("CL") ?? "", Option = "/I\"" + Path.Combine(Include, Best.ToString(), "ucrt") + "\"";
		if (!Old.Contains(Option)) Environment.SetEnvironmentVariable("CL", (Option + " " + Old).Trim());
	}
}