// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "SaveLevel.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API USaveLevel : public USaveGame
{
	GENERATED_BODY()

public:
	USaveLevel(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
	{
	}
};
