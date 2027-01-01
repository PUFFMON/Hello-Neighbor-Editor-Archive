// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Framework/Util.h"

USosedPathFollowingComponent::USosedPathFollowingComponent()
{
}

void USosedPathFollowingComponent::SetMoveSegment(int32 SegmentStartIndex)
{
	Super::SetMoveSegment(SegmentStartIndex);
	OnSetMoveSegment.Broadcast(SegmentStartIndex, Path);
}

void USosedPathFollowingComponent::SetMovementComponent(UNavMovementComponent* MoveComp)
{
	Super::SetMovementComponent(MoveComp);
	CharacterMoveComponent = Cast<UCharacterMovementComponent>(MoveComp);
}

void USosedPathFollowingComponent::OnActorBump(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::OnActorBump(SelfActor, OtherActor, NormalImpulse, Hit);
}

void USosedPathFollowingComponent::OnMoveBlockedBy(const FHitResult& BlockingImpact)
{
	OnMoveBlock.Broadcast(BlockingImpact);
}
