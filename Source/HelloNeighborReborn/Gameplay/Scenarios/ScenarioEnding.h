#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioEnding.generated.h"

class AActor;

UCLASS()
class HELLONEIGHBORREBORN_API AScenarioEnding : public AScenario
{
	GENERATED_BODY()

public:
	AScenarioEnding();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AActor*> RemoveObjects;

	int32 m_nState;
	float m_fAlpha;
	FVector m_vStartLocation;
	FVector m_vTargetLocation;
	FRotator m_rStartRotation;
	FRotator m_rTargetRotation;

protected:
	virtual void NotifyFinish(const FString& tag) override;
	virtual void NotifyStart() override;
};
