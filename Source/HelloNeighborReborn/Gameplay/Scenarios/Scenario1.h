// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "Scenario1.generated.h"

class AActor;
class ABed;
class AFlatActor;
class ASwitcher;
class ATasksPaper;
class AWindow;
class FHudImage;
class UTexture2D;

/** The start of the game: moving into the house, with a list of things to do. Started by the level. */
UCLASS()
class HELLONEIGHBORREBORN_API AScenario1 : public AScenario
{
	GENERATED_BODY()

public:
	AScenario1();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void StartScenario() override;
	virtual void MatineFinished(const FString& Tag) override;

	/** The first round is over. Bound to AHelloNeighborRebornGameMode::OnResetRound. */
	void ResetRound();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	AActor* PlayerCar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	TArray<AActor*> DestroyObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	TArray<AActor*> DestroyFinishObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	TSubclassOf<class ATasksPaper> TasksPaperClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	ASwitcher* Switcher;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	AActor* ViewHouseZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	AActor* MoveObjectsZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	TArray<AFlatActor*> MoveObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario1")
	UTexture2D* BinocularTexture;

	/** 0 = not running, 1 = cutscene, 2 = the paper comes, 3 = things to do, 4 = everything done, go to bed. */
	int32 State;
	bool bSwitched;
	bool bHouseViewed;
	bool bMoved;

	/** The paper: 0 = at the player, 1 = on the wall. */
	float Blend;

	/** The bed that starts the next round. It can not be used before everything is done. */
	ABed* Bed;

	/** Frame of the binoculars during the cutscene. */
	FHudImage* Binocular;

	/** Not used by the decoded functions. */
	uint8 Unknown_3E0[24];
	ATasksPaper* Paper;

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void OnActiveTutorialBed();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void OnSlipBed();

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void ShowBinacular();

private:
	/** Windows of the neighbour's house. */
	static TArray<AWindow*> GetTrapWindows();
	static void SetBoarded(AWindow* Window, bool bBoarded);
	void TickPaper(float DeltaSeconds);
	void TickTasks();
};
