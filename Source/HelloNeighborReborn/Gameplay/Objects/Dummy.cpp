#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Dummy.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ADummy::ADummy()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ADummy::BeginPlay()
{
	Super::BeginPlay();
}

void ADummy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}