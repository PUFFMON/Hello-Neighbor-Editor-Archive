#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_DoorWithBucket.h"

UNavArea_DoorWithBucket::UNavArea_DoorWithBucket()
{
	AreaFlags |= (1 << ENavAreaFlag::DoorWithBucket);
	DrawColor = FColor(100, 255, 200, 255);
	DefaultCost = 100.0f;
}