// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehJump.generated.h"

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehJump : public UBehavior
{
	GENERATED_BODY()

public:
	UBehJump();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehJump* FastInit(const FVector& tgrLocation);


protected:
	virtual bool IsSelfInterruptable() override;
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

private:
	float deltaHeight;
	FVector tgrLocation;
	FVector srcLocation;
	float speedZ;
	float speedXY;
	float sumTime;
	float curTime;
	FVector directionXY;
};
