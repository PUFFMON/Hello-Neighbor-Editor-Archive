// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Device.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ADevice::ADevice()
{
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ADevice::BeginPlay()
{
	Super::BeginPlay();
}

void ADevice::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
