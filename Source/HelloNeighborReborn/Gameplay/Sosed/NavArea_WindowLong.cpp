// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_WindowLong.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_WindowLong::UNavArea_WindowLong()
{
	AreaFlags |= (1 << (uint8)ENavAreaFlag::WindowLong);
	DrawColor = FColor(255, 0, 0, 255);
}
