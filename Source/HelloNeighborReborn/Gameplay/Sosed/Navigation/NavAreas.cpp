// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"

UNavArea_Block::UNavArea_Block()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::Block);
	DrawColor = FColor(255, 0, 0);
}

UNavArea_Door::UNavArea_Door()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::Door);
	DefaultCost = 1.0f;
	FixedAreaEnteringCost = 1.0f;
	DrawColor = FColor(100, 255, 200);
}

UNavArea_Elevator::UNavArea_Elevator()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::Elevator);
	DefaultCost = 10.0f;
	DrawColor = FColor(128, 64, 255);
}

UNavArea_Long::UNavArea_Long()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::Long);
	DefaultCost = 1000.0f;
	DrawColor = FColor(100, 255, 100);
}

UNavArea_Mechanic::UNavArea_Mechanic()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::Mechanic);
	DefaultCost = 10.0f;
	DrawColor = FColor(255, 100, 100);
}

UNavArea_OutDoors::UNavArea_OutDoors()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::OutDoors);
	DefaultCost = 10.0f;
	DrawColor = FColor(100, 255, 200);
}

UNavArea_Window::UNavArea_Window()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::Window);
	DrawColor = FColor(255, 255, 255);
}

UNavArea_WindowLong::UNavArea_WindowLong()
{
	AreaFlags |= (1 << (int32)ENavAreaFlag::WindowLong);
	DefaultCost = 10.0f;
	DrawColor = FColor(255, 0, 0);
}
