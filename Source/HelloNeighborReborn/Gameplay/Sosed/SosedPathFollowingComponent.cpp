#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"

USosedPathFollowingComponent::USosedPathFollowingComponent()
{
}

void USosedPathFollowingComponent::SetMovementComponent(UNavMovementComponent* MoveComp)
{
	Super::SetMovementComponent(MoveComp);
	CharacterMoveComponent = Cast<UCharacterMovementComponent>(MoveComp);
}

void USosedPathFollowingComponent::OnActorBump(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::OnActorBump(SelfActor, OtherActor, NormalImpulse, Hit);
	if (Hit.bBlockingHit) OnMoveBlocked.Broadcast(Hit);
}

void USosedPathFollowingComponent::OnMoveBlockedBy(const FHitResult& BlockingImpact)
{
	OnMoveBlocked.Broadcast(BlockingImpact);
}

void USosedPathFollowingComponent::SetMoveSegment(int32 SegmentStartIndex)
{
	Super::SetMoveSegment(SegmentStartIndex);
	OnMoveSegment.Broadcast(SegmentStartIndex, Path);
}
