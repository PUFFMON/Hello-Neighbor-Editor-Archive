#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioDream2.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API AScenarioDream2 : public AScenario
{
	GENERATED_BODY()

protected:
	virtual void NotifyFinish(const FString& tag) override;
	virtual void NotifyStart() override;
};
