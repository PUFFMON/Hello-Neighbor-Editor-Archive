#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioDream1.generated.h"

class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API AScenarioDream1 : public AScenario
{
	GENERATED_BODY()

public:
	AScenarioDream1();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AFlatActor*> RestoreObjects;

	int32 m_nState;

protected:
	virtual void NotifyStart() override;
};
