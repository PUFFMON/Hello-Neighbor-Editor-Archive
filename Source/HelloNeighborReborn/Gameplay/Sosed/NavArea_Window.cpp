// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavArea_Window.h"
#include "Gameplay/Sosed/NavAreaHelper.h"

UNavArea_Window::UNavArea_Window()
{
	AreaFlags |= (1 << (uint8)ENavAreaFlag::Window);
	DrawColor = FColor(255, 255, 255, 255);
}
