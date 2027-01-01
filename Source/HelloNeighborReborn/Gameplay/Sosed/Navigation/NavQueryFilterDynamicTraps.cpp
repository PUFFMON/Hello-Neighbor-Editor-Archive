#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavQueryFilterDynamicTraps.h"
#include "Gameplay/Sosed/Navigation/NavArea_Block.h"
#include "Gameplay/Sosed/Navigation/NavArea_Door.h"
#include "Gameplay/Sosed/Navigation/NavArea_DoorWithBucket.h"
#include "Gameplay/Sosed/Navigation/NavArea_DoorWithChair.h"
#include "Gameplay/Sosed/Navigation/NavArea_Elevator.h"
#include "Gameplay/Sosed/Navigation/NavArea_Long.h"
#include "Gameplay/Sosed/Navigation/NavArea_Mechanic.h"
#include "Gameplay/Sosed/Navigation/NavArea_OutDoors.h"
#include "Gameplay/Sosed/Navigation/NavArea_Window.h"
#include "Gameplay/Sosed/Navigation/NavArea_WindowLong.h"

// Through doors (with a chair or a bucket on them too), mechanisms, elevators, the outdoors and windows; never through blocks
UNavQueryFilterDynamicTraps::UNavQueryFilterDynamicTraps()
{
	FNavigationFilterArea Area;
	Area.AreaClass = UNavArea_Door::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_DoorWithChair::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_DoorWithBucket::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_Mechanic::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_Elevator::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_OutDoors::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_Window::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_WindowLong::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_Block::StaticClass();
	Area.bIsExcluded = true;
	Areas.Add(Area);
	Area.AreaClass = UNavArea_Long::StaticClass();
	Area.bIsExcluded = false;
	Areas.Add(Area);
}
