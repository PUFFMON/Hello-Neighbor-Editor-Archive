#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_DoorWithChair.h"

UNavArea_DoorWithChair::UNavArea_DoorWithChair()
{
	AreaFlags |= (1 << ENavAreaFlag::DoorWithChair);
	DrawColor = FColor(100, 255, 200, 255);
	DefaultCost = 500.0f;
}