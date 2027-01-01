// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_Mechanic.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_Mechanic::UNavArea_Mechanic()
{
	DrawColor = FColor(255, 100, 100);
	AreaFlags |= 1 << (int32)ENavAreaFlag::Mechanic;
	DefaultCost = 10.0f;
}
