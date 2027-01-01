#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/DoorPart.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ADoorPart::ADoorPart()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ADoorPart::BeginPlay()
{
	Super::BeginPlay();
}

void ADoorPart::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
