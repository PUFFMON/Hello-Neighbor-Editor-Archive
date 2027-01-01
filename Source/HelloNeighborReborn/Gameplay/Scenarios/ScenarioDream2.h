// AScenarioDream2: size 0x3A8 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioDream2.generated.h"

// The second dream: the city matinee of the scenario Blueprint ("DreamCity", the cursor hidden meanwhile), then the
// level restored
UCLASS()
class HELLONEIGHBORREBORN_API AScenarioDream2 : public AScenario
{
	GENERATED_BODY()

protected:
	virtual void NotifyFinish(const FString& tag) override;
	virtual void NotifyStart() override;
};
