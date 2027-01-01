// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_Long.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_Long::UNavArea_Long()
{
	AreaFlags |= (1 << (uint8)ENavAreaFlag::Long);
	DrawColor = FColor(100, 255, 100, 255);
	DefaultCost = 1000.0f;
}
