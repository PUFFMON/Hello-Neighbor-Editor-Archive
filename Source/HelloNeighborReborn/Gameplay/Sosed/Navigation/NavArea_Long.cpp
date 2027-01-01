#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_Long.h"

UNavArea_Long::UNavArea_Long()
{
	AreaFlags |= (1 << ENavAreaFlag::Long);
	DrawColor = FColor(100, 255, 100, 255);
	DefaultCost = 1000.0f;
}
