#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavArea_Window.h"

UNavArea_Window::UNavArea_Window()
{
	AreaFlags |= (1 << ENavAreaFlag::Window);
	DrawColor = FColor(255, 255, 255, 255);
}
