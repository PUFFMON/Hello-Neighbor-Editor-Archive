// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/DoorPart.h"

ADoorPart::ADoorPart()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Physic;
}
