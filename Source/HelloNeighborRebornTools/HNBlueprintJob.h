// Not part of the original game. One Blueprint being rebuilt by HNImport -mode=blueprints.

#pragma once

struct FHNBlueprintJob
{
	int32 ClassIndex;
	int32 SuperIndex;
	TArray<int32> Properties;
	FString PackageName;
	FString AssetName;
	bool bWidget;
	bool bAnim;
	UBlueprint* Blueprint;

	FHNBlueprintJob() : ClassIndex(0), SuperIndex(0), bWidget(false), bAnim(false), Blueprint(nullptr) {}
};
