#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_OutDoors.h"

UNavArea_OutDoors::UNavArea_OutDoors()
{
	AreaFlags |= (1 << ENavAreaFlag::OutDoors);
	DrawColor = FColor(100, 255, 200, 255);
	DefaultCost = 10.0f;
}
