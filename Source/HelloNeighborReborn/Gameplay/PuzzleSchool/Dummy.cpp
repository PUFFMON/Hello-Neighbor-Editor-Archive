// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Dummy.h"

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

void ADummy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
