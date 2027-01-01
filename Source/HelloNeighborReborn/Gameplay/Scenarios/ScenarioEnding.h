// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioEnding.generated.h"

class AActor;

/** Behind the last door (AExit): the view glides to the start of the cutscene, then back to the main menu. */
UCLASS()
class HELLONEIGHBORREBORN_API AScenarioEnding : public AScenario
{
	GENERATED_BODY()

public:
	AScenarioEnding();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void StartScenario() override;
	virtual void MatineFinished(const FString& Tag) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ScenarioEnding")
	TArray<AActor*> RemoveObjects;

	/** 1 = the view moves, 2 = cutscene. */
	int32 State;
	float Blend;
	FVector FromLocation;
	FVector ToLocation;
	FRotator FromRotation;
	FRotator ToRotation;
};
