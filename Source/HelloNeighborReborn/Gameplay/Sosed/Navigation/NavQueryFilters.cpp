// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Navigation/NavQueryFilters.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"

/** Adds one area to a filter. The other override flags are left uninitialised in the original. */
static void AddFilterArea(TArray<FNavigationFilterArea>& Areas, TSubclassOf<UNavArea> AreaClass, bool bExcluded)
{
	FNavigationFilterArea Area;
	FMemory::Memzero(&Area, sizeof(Area));
	Area.AreaClass = AreaClass;
	Area.TravelCostOverride = 1.0f;
	Area.bIsExcluded = bExcluded;
	Areas.Add(Area);
}

UNavQueryFilterDynamic::UNavQueryFilterDynamic()
{
	AddFilterArea(Areas, UNavArea_Door::StaticClass(), false);
	AddFilterArea(Areas, UNavArea_Mechanic::StaticClass(), false);
	AddFilterArea(Areas, UNavArea_Elevator::StaticClass(), false);
	AddFilterArea(Areas, UNavArea_OutDoors::StaticClass(), false);
	AddFilterArea(Areas, UNavArea_Block::StaticClass(), true);
	AddFilterArea(Areas, UNavArea_Long::StaticClass(), false);
}

UNavQueryFilterStatic::UNavQueryFilterStatic()
{
	AddFilterArea(Areas, UNavArea_Door::StaticClass(), true);
	AddFilterArea(Areas, UNavArea_Mechanic::StaticClass(), true);
	AddFilterArea(Areas, UNavArea_Elevator::StaticClass(), true);
	AddFilterArea(Areas, UNavArea_OutDoors::StaticClass(), true);
	AddFilterArea(Areas, UNavArea_Block::StaticClass(), true);
	AddFilterArea(Areas, UNavArea_Long::StaticClass(), false);
}
