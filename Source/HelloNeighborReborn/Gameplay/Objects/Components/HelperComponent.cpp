// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

UHelperComponent::UHelperComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
}

void UHelperComponent::SaveState(int32 Slot)
{
	// The original passes the same slot every time round, so SaveState(0) does not fill slot 1.
	for (int32 Index = Slot; Index < 2; ++Index)
	{
		OnSaveState.Broadcast(Slot);
	}
}
