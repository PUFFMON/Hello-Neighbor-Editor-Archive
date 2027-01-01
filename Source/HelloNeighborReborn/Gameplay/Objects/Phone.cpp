#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Phone.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

APhone::APhone()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Static;
}

void APhone::BeginPlay()
{
	Super::BeginPlay();
}

void APhone::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}