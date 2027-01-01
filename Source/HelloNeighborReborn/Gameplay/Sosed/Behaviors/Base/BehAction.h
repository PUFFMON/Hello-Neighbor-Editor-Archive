// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAction.generated.h"

class AFlatActor;
class AMechanic;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehAction : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAction();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehAction* FastInit(AFlatActor* pTarget, AMechanic* pMechanic);

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;

private:
	AFlatActor* pTarget;
	AMechanic* pMechanic;
};
