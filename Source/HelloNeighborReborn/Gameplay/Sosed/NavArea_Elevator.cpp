// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_Elevator.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_Elevator::UNavArea_Elevator()
{
	DrawColor = FColor(128, 64, 255);
	AreaFlags |= 1 << (int32)ENavAreaFlag::Elevator;
	DefaultCost = 10.0f;
}
