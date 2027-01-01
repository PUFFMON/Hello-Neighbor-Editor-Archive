#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehJump.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehJump : public UBehavior
{
	GENERATED_BODY()

public:
	UBehJump();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual bool IsStoppable() override;
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

	float m_fHeight;
	FVector m_vLocation;
	FVector m_vStart;
	float m_fSpeedZ;
	float m_fSpeed;
	float m_fDuration;
	float m_fTime;
	FVector m_vDirection;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehJump* FastInit(const FVector& tgrLocation);
};
