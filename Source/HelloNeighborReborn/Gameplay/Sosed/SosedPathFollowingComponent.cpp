// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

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

void USosedPathFollowingComponent::SetMoveSegment(int32 SegmentStartIndex)
{
	Super::SetMoveSegment(SegmentStartIndex);
	OnPathSegment.Broadcast(SegmentStartIndex, Path);
}
