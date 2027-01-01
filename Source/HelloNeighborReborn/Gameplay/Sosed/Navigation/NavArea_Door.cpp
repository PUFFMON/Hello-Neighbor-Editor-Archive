#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_Door.h"

UNavArea_Door::UNavArea_Door()
{
	AreaFlags |= (1 << ENavAreaFlag::Door);
	DrawColor = FColor(100, 255, 200, 255);
}
