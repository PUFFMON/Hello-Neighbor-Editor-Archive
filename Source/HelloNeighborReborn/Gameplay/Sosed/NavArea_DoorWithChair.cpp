// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_DoorWithChair.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_DoorWithChair::UNavArea_DoorWithChair()
{
	DrawColor = FColor(100, 255, 200);
	AreaFlags |= 1 << (int32)ENavAreaFlag::DoorWithChair;
	DefaultCost = 500.0f;
}
