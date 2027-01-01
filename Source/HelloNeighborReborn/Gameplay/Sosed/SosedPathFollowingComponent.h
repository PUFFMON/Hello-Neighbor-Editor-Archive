#pragma once

#include "HNTypes.h"
#include "SosedPathFollowingComponent.generated.h"

class UCharacterMovementComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FSosedMoveSegment, int32, FNavPathSharedPtr&);
DECLARE_MULTICAST_DELEGATE_OneParam(FSosedMoveBlocked, const FHitResult&);

UCLASS()
class HELLONEIGHBORREBORN_API USosedPathFollowingComponent : public UPathFollowingComponent
{
	GENERATED_BODY()

public:
	USosedPathFollowingComponent();

	virtual void SetMovementComponent(UNavMovementComponent* MoveComp) override;
	virtual void OnActorBump(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit) override;
	virtual void OnMoveBlockedBy(const FHitResult& BlockingImpact) override;

	FSosedMoveSegment OnMoveSegment;
	FSosedMoveBlocked OnMoveBlocked;

	virtual void SetMoveSegment(int32 SegmentStartIndex) override;

protected:
	UPROPERTY(Transient)
	UCharacterMovementComponent* CharacterMoveComponent;
};
