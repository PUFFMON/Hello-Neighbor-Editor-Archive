// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "NavQueryFilters.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UNavQueryFilterDynamic : public UNavigationQueryFilter
{
	GENERATED_BODY()

public:
	UNavQueryFilterDynamic();
};

UCLASS()
class HELLONEIGHBORREBORN_API UNavQueryFilterStatic : public UNavigationQueryFilter
{
	GENERATED_BODY()

public:
	UNavQueryFilterStatic();
};
