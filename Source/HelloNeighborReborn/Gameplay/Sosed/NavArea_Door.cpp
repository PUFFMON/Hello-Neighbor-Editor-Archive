// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_Door.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_Door::UNavArea_Door()
{
	DrawColor = FColor(100, 255, 200);
	AreaFlags |= 1 << (int32)ENavAreaFlag::Door;
}
