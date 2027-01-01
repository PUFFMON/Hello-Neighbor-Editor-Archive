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

void ADevice::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}