#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_Mechanic.h"

UNavArea_Mechanic::UNavArea_Mechanic()
{
	AreaFlags |= (1 << ENavAreaFlag::Mechanic);
	DrawColor = FColor(255, 100, 100, 255);
	DefaultCost = 10.0f;
}
