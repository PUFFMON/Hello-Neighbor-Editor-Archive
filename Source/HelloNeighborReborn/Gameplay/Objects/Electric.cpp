// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Electric.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

AElectric::AElectric()
{
	ElectricComponent = CreateDefaultSubobject<UElectricComponent>(TEXT("ElectricComponent"));
}
