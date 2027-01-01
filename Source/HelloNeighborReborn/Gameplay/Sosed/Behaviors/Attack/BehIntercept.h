// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehIntercept.generated.h"

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehIntercept : public UBehavior
{
	GENERATED_BODY()

public:
	UBehIntercept();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnTick(float deltaTime) override;
	virtual void OnStart() override;
};
