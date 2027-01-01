// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Socket.h"

ASocket::ASocket()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
}
