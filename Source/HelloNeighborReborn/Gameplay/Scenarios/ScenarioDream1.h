// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioDream1.generated.h"

class AFlatActor;

/** The dream in which the neighbour looks for the player. It ends when the player hides from him. In the map it is the second one (DreamIndex 2). */
UCLASS()
class HELLONEIGHBORREBORN_API AScenarioDream1 : public AScenario
{
	GENERATED_BODY()

public:
	AScenarioDream1();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void StartScenario() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ScenarioDream1")
	TArray<AFlatActor*> RestoreObjects;

	/** 1 = running. */
	int32 State;
};
