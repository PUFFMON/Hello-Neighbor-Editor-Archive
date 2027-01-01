// AScenarioDream1: size 0x3C0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioDream1.generated.h"

class AFlatActor;

// The first dream: the restore objects back at their places, the lighting of the dream, the player and the Neighbor at
// their dream points (APoint "PointDreamFirstPerson", "PointDreamSosed"); caught while the game mode does not restore
// the level by itself: the player back at his start and the dream again
UCLASS()
class HELLONEIGHBORREBORN_API AScenarioDream1 : public AScenario
{
	GENERATED_BODY()

public:
	AScenarioDream1();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> RestoreObjects;   // 0x3A8

	// 1: the dream started
	int32 m_nState;   // 0x3B8

protected:
	virtual void NotifyStart() override;
};
