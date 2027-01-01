// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioDream2.generated.h"

/** A dream that is only a cutscene. In the map it is the first one (DreamIndex 1). */
UCLASS()
class HELLONEIGHBORREBORN_API AScenarioDream2 : public AScenario
{
	GENERATED_BODY()

public:
	virtual void StartScenario() override;
	virtual void MatineFinished(const FString& Tag) override;
};
