#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_Elevator.h"

UNavArea_Elevator::UNavArea_Elevator()
{
	AreaFlags |= (1 << ENavAreaFlag::Elevator);
	DrawColor = FColor(128, 64, 255, 255);
	DefaultCost = 10.0f;
}
