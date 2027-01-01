#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveDir.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveDir : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveDir();

	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

	FVector m_vLastDelta;
	float m_fStuckTime;
	FVector m_vLocation;
	float m_fYaw;
	float m_fElapsed;
	float m_fTimeout;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehMoveDir* FastInit(const FVector& location, float rotationYaw);
};
