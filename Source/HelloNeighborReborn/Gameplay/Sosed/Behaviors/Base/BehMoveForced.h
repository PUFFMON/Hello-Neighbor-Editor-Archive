// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveForced.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveForced : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveForced();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehMoveForced* FastInit(const FVector& location, float rotationYaw = -1.0f);


protected:
	virtual void OnDestroy() override;
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual FVector OnGetVelocity() override;

private:
	FVector m_vPos;
	float m_fRotYaw;
};
