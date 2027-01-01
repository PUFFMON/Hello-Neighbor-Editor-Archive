// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/World/LogicVolume.h"

ALogicVolume::ALogicVolume()
{
	GetBrushComponent()->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	GetBrushComponent()->SetCollisionResponseToChannel(ECC_Flat, ECR_Ignore);
}

bool ALogicVolume::IsInside(EVolumeType VolumeType, const FVector& Location)
{
	for (TObjectIterator<ALogicVolume> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->Type == VolumeType && It->GetRootComponent()->Bounds.GetBox().IsInside(Location))
		{
			return true;
		}
	}
	return false;
}
