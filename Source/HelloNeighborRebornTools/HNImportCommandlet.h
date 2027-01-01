// Not part of the original game. HNImport commandlet: builds the editor-side assets of the rebuilt project from the
// converted game data.
//
//   UE4Editor-Cmd.exe HelloNeighborReborn.uproject -run=HNImport -mode=<mode> [-list=<file>] [-out=<file>] [-hnx=<file>] [-graphs=<file>]
//
// Modes
//   resave      loads every package named in -list (one long package name per line), reports what it contains and
//               saves it again through the engine (so the editor writes its own asset registry data)
//   check       like resave, without saving (load test)
//   gc          loads every package of -list, collecting garbage every -every=<n> packages and at the end
//   dumprefl    writes the game module's reflection (-out=<file>) for comparison with the original's (ue4dec compare-refl)
//   dumpapi     writes the reflection of every native class, struct, function and enum (-out=<file>) for ue4dec bp-graphs
//   cues        creates the sound cues of an HNX file (nodes, properties and the editor graph)
//   structs     creates the user-defined structs of an HNX file with their original members (names, GUIDs, types)
//   enums       gives the user-defined enums of an HNX file their display names as editor metadata
//   blueprints  creates every Blueprint class of an HNX file (components, variables, widget trees, class defaults) and,
//               with -graphs, the event graphs and functions rebuilt from the original bytecode
//   map         rebuilds a map from the HNX file of its cooked level (-hnx), with the baked lighting textures
//               (-textures=<ue4dec baked-textures file>), the landscape (-landscape=<ue4dec landscape-export file>) and
//               the level Blueprint's graphs (-graphs)
//   play        plays a map as Play In Editor does, headless (-map=<long package name>, -frames=<n>, -sessions=<n>,
//               -previews=<actor classes spawned in preview worlds first, as Content Browser thumbnails are>), listing
//               the play level's actors in the order they begin play
//   matpatch    edits material graphs from a patch file (-patch=<file>, -only=<packages>; see HNMaterialPatch.cpp) and
//               saves them

#pragma once

#include "Commandlets/Commandlet.h"
#include "HNImportCommandlet.generated.h"

class FHnxFile;
struct FHnxObject;
struct FHNBlueprintJob;
class ALandscape;
class AInstancedFoliageActor;

UCLASS()
class UHNImportCommandlet : public UCommandlet
{
	GENERATED_UCLASS_BODY()

	virtual int32 Main(const FString& Params) override;

private:
	int32 Resave(const TArray<FString>& PackageNames);
	bool SaveAsset(UObject* Asset);
	void DumpReflection(const FString& OutFile);
	void DumpApi(const FString& OutFile);
	UPackage* NewAssetPackage(const FString& PackageName, const FString& AssetName);

	int32 BuildSoundCues(FHnxFile& Hnx);
	int32 BuildUserStructs(FHnxFile& Hnx);
	int32 FixUserEnums(FHnxFile& Hnx);

	int32 BuildBlueprints(FHnxFile& Hnx);
	void RebuildComponents(FHnxFile& Hnx, FHNBlueprintJob& Job, TSet<FName>& ComponentVariables);
	void RebuildVariables(FHnxFile& Hnx, FHNBlueprintJob& Job, const TSet<FName>& ComponentVariables);
	void RebuildWidgetTree(FHnxFile& Hnx, FHNBlueprintJob& Job);
	void RebuildWidgetAnimations(FHnxFile& Hnx, FHNBlueprintJob& Job);
	void BuildBlueprintSignatures(FHnxFile& Hnx, FHNBlueprintJob& Job);
	void BuildBlueprintGraphs(FHnxFile& Hnx, FHNBlueprintJob& Job);
	void BuildAnimGraph(FHnxFile& Hnx, FHNBlueprintJob& Job);
	bool SetupAnimNode(FHnxFile& Hnx, const FHnxObject& CDO, class UAnimGraphNode_Base* Node, const FString& PropertyName,
		TArray<TPair<FString, int32>>* OutLinks, int32* OutCacheLink, TArray<struct FExposedValueCopyRecord>* OutCopies);
	void GetAnimPinsShown(FHNBlueprintJob& Job, const TMap<FString, class UAnimGraphNode_Base*>& NodesByProperty, TMap<class UAnimGraphNode_Base*, TSet<FName>>& Shown);
	int32 BuildAnimPins(FHnxFile& Hnx, FHNBlueprintJob& Job, const TMap<FString, class UAnimGraphNode_Base*>& NodesByProperty, const TArray<class UAnimGraphNode_Base*>& NodesByIndex);
	bool CompileBlueprintChecked(UBlueprint* BP, bool bReport = true);
	void AddDispatcherParamsFromGraphs(FHNBlueprintJob& Job, FName Name);
	bool FinishBlueprint(UBlueprint* BP);

	int32 BuildMap(FHnxFile& Hnx, const FString& TexturesFile, const FString& LandscapeFile);
	int32 BuildBakedTextures(FHnxFile& Hnx, UPackage* Package, const FString& File);
	ALandscape* BuildLandscape(FHnxFile& Hnx, UWorld* World, int32 CookedLandscape, const FString& DataFile);
	AInstancedFoliageActor* BuildFoliage(FHnxFile& Hnx, UWorld* World, int32 CookedFoliage);

	int32 PlayMap(const FString& MapName, int32 Frames, int32 Sessions, const TArray<FString>& PreviewClasses);
	int32 PatchMaterials(const FString& PatchFile, const TArray<FString>& Only);

	int32 Errors;
	bool bCheckOnly;
	FString GraphsFile;
};
