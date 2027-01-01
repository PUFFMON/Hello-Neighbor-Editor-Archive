// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Navigation/PathFollowingComponent.h"
#include "SosedPathFollowingComponent.generated.h"

class UCharacterMovementComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnPathSegment, int32, FNavPathSharedPtr);

UCLASS()
class HELLONEIGHBORREBORN_API USosedPathFollowingComponent : public UPathFollowingComponent
{
	GENERATED_BODY()

public:
	USosedPathFollowingComponent();

	virtual void SetMovementComponent(UNavMovementComponent* MoveComp) override;

	/** He starts with the next piece of the path: index of its first point, path. */
	FOnPathSegment OnPathSegment;

protected:
	virtual void SetMoveSegment(int32 SegmentStartIndex) override;

	UPROPERTY(Transient)
	UCharacterMovementComponent* CharacterMoveComponent;
};
