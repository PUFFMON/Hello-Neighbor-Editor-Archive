// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTake.generated.h"

class AFlatActor;
class AStand;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehTake : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTake();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehTake* FastInit(AFlatActor* pTargetActor, ESosedSocket socket = ESosedSocket::SS_Hand);

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;

private:
	AStand* CheckStand(AFlatActor* pObject);
	AFlatActor* pTargetActor;
	AStand* pStand;
	ESosedSocket socket;
};
