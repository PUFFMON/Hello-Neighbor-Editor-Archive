#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_Block.h"

UNavArea_Block::UNavArea_Block()
{
	AreaFlags |= (1 << ENavAreaFlag::Block);
	DrawColor = FColor(255, 0, 0, 255);
	DefaultCost = 1000.0f;
}