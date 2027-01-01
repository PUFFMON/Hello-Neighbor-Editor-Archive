// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_OutDoors.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_OutDoors::UNavArea_OutDoors()
{
	DrawColor = FColor(100, 255, 200);
	AreaFlags |= 1 << (int32)ENavAreaFlag::OutDoors;
	DefaultCost = 10.0f;
}
