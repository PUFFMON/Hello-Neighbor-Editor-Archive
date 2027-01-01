// UBehJump: size 0xB0 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehJump.generated.h"

// Jumps through a window to a location (put on the floor below it): a ballistic jump 100 above his start (or up to
// the location when it is higher), the jump animations played meanwhile; the window glass he flies through breaks.
// It cannot be interrupted.
//
// States: 19 the start animation, 4 the loop animation, 21 the landing animation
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

	// The height of the jump above his start
	float m_fHeight;   // 0x78
	// Where he lands
	FVector m_vLocation;   // 0x7C
	FVector m_vStart;   // 0x88
	// The vertical speed at the start
	float m_fSpeedZ;   // 0x94
	// The horizontal speed
	float m_fSpeed;   // 0x98
	// The time of the jump
	float m_fDuration;   // 0x9C
	float m_fTime;   // 0xA0
	// The horizontal direction
	FVector m_vDirection;   // 0xA4


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehJump* FastInit(const FVector& tgrLocation);   // flags 0x04C20401, parms 0x18
};
