// USosedPathFollowingComponent: size 0x3C0 in the original build, class flags 0x20B00084, config Engine

#pragma once

#include "HNTypes.h"
#include "SosedPathFollowingComponent.generated.h"

class UCharacterMovementComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FSosedMoveSegment, int32, FNavPathSharedPtr&);
DECLARE_MULTICAST_DELEGATE_OneParam(FSosedMoveBlocked, const FHitResult&);

// The Neighbor's path following: broadcasts OnMoveSegment when a path segment starts and OnMoveBlocked when something
// blocks the way, and keeps the character movement component
UCLASS()
class HELLONEIGHBORREBORN_API USosedPathFollowingComponent : public UPathFollowingComponent
{
	GENERATED_BODY()

public:
	USosedPathFollowingComponent();

	virtual void SetMovementComponent(UNavMovementComponent* MoveComp) override;
	virtual void OnActorBump(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit) override;
	// Broadcasts OnMoveBlocked
	virtual void OnMoveBlockedBy(const FHitResult& BlockingImpact) override;

	// A path segment starts (its start index, the path)
	FSosedMoveSegment OnMoveSegment;   // 0x390
	// Something blocks the way
	FSosedMoveBlocked OnMoveBlocked;   // 0x400

	// Broadcasts OnMoveSegment
	virtual void SetMoveSegment(int32 SegmentStartIndex) override;

protected:
	UPROPERTY(Transient)
	UCharacterMovementComponent* CharacterMoveComponent;   // 0x470

};
