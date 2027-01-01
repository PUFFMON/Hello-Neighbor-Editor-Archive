// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWaitChange.generated.h"

class ADoor;
class AFlatActor;
class AMechanic;
class AStand;
class ASwitcher;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehWaitChange : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWaitChange();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehWaitChange* FastInit(AFlatActor* pTarget);


protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

private:
	AMechanic* pMechanic;
	AStand* pStand;
	ADoor* pDoor;
	ASwitcher* pSwitcher;
	TArray<bool> wasClosed;
};
