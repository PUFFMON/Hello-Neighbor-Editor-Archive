#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_WindowLong.h"

UNavArea_WindowLong::UNavArea_WindowLong()
{
	AreaFlags |= (1 << ENavAreaFlag::WindowLong);
	DrawColor = FColor(255, 0, 0, 255);
}
