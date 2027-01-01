#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/BulbHolder.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ABulbHolder::ABulbHolder()
{
	BulbCastShadow = true;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Static;
}