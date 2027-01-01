// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_Block.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_Block::UNavArea_Block()
{
	AreaFlags |= (1 << (uint8)ENavAreaFlag::Block);
	DrawColor = FColor(255, 0, 0, 255);
	DefaultCost = 1000.0f;
}
