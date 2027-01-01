// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "Scenario.generated.h"

class AHuman;
class APlayerController;
class ASosed;

UCLASS()
class HELLONEIGHBORREBORN_API AScenario : public AActor
{
	GENERATED_BODY()

public:
	AScenario();
	virtual void BeginPlay() override;

	/** A cutscene is over. The level calls OnFinishMatine for it. */
	virtual void MatineFinished(const FString& Tag);
	virtual void StartScenario();

	/** 1 and 2: started by the game mode as a dream. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scenario")
	int32 DreamIndex;

	/** The player of this level. */
	AHuman* Human;

	/** The neighbour of this level. */
	ASosed* Sosed;

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void OnFinishMatine(FString tag);

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void Start();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void StartMatine(const FString& tag);

protected:
	APlayerController* GetPlayerController() const;
	void ShowCross(bool bShow) const;

	/** The neighbour does nothing for the rest of the scene. */
	void StopSosed(float Time) const;
	static void SetWeather(int32 Number);
};
