// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_DoorWithBucket.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_DoorWithBucket::UNavArea_DoorWithBucket()
{
	DrawColor = FColor(100, 255, 200);
	AreaFlags |= 1 << (int32)ENavAreaFlag::DoorWithBucket;
	DefaultCost = 100.0f;
}
