// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/NavQueryFilterDynamicBlock.h"
#include "Gameplay/Sosed/NavArea_Door.h"
#include "Gameplay/Sosed/NavArea_DoorWithChair.h"
#include "Gameplay/Sosed/NavArea_DoorWithBucket.h"
#include "Gameplay/Sosed/NavArea_Mechanic.h"
#include "Gameplay/Sosed/NavArea_Elevator.h"
#include "Gameplay/Sosed/NavArea_OutDoors.h"
#include "Gameplay/Sosed/NavArea_Window.h"
#include "Gameplay/Sosed/NavArea_WindowLong.h"
#include "Gameplay/Sosed/NavArea_Block.h"
#include "Gameplay/Sosed/NavArea_Long.h"

UNavQueryFilterDynamicBlock::UNavQueryFilterDynamicBlock()
{
	FNavigationFilterArea navFilter;
	navFilter.AreaClass = UNavArea_Door::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_DoorWithChair::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_DoorWithBucket::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_Mechanic::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_Elevator::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_OutDoors::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_Window::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_WindowLong::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_Block::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
	navFilter.AreaClass = UNavArea_Long::StaticClass();
	navFilter.bIsExcluded = false;
	Areas.Add(navFilter);
}
