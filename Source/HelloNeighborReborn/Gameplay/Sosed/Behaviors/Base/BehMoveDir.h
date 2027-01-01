// UBehMoveDir: size 0x98 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveDir.generated.h"

// Walks straight to a location (put on the floor below it), turned to it; at the location (or stuck for 2 seconds) he
// is set there and turns to a yaw (under 360)
UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveDir : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveDir();

	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

	// From the Neighbor to the location, the tick before
	FVector m_vLastDelta;   // 0x78
	// The time the 2D distance has not changed
	float m_fStuckTime;   // 0x84
	FVector m_vLocation;   // 0x88
	// The yaw at the end (360 or more: none)
	float m_fYaw;   // 0x94


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehMoveDir* FastInit(const FVector& location, float rotationYaw);   // flags 0x04C20401, parms 0x18
};
