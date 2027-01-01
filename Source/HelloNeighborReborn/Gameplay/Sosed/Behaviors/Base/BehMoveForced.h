#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveForced.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveForced : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveForced();

	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual FVector OnGetSpeed() override;

	FVector m_vLocation;
	float m_fYaw;
	float m_fBlockedTime;
	bool m_bMovementWasActive;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehMoveForced* FastInit(const FVector& location, float rotationYaw);
};
