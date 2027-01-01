// UBehMoveForced: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveForced.generated.h"

// Moves the Neighbor straight to a location without a path at his walk speed (his movement component off): the
// last steps to a point the path did not reach (UBehMoveLow)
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

	FVector m_vLocation;   // 0x78
	// Set by FastInit, never read
	float m_fYaw;   // 0x84


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehMoveForced* FastInit(const FVector& location, float rotationYaw);   // flags 0x04C20401, parms 0x18
};
