// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Navigation/PathFollowingComponent.h"
#include "SosedPathFollowingComponent.generated.h"

class AActor;
class UCharacterMovementComponent;
class UNavMovementComponent;

UCLASS()
class HELLONEIGHBORREBORN_API USosedPathFollowingComponent : public UPathFollowingComponent
{
	GENERATED_BODY()

public:
	USosedPathFollowingComponent();

	virtual void SetMoveSegment(int32 SegmentStartIndex) override;
	virtual void SetMovementComponent(UNavMovementComponent* MoveComp) override;
	virtual void OnActorBump(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit) override;
	virtual void OnMoveBlockedBy(const FHitResult& BlockingImpact) override;
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSetMoveSegment, int32, FNavPathSharedPtr const&);
	FOnSetMoveSegment OnSetMoveSegment;
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnMoveBlock, FHitResult const&);
	FOnMoveBlock OnMoveBlock;

protected:
	UPROPERTY(Transient)
	UCharacterMovementComponent* CharacterMoveComponent;
};
