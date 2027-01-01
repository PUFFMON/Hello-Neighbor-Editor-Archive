// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/SimpleStatic.h"
#include "Framework/Util.h"

ASimpleStatic::ASimpleStatic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
}

void ASimpleStatic::GetNavigationData(FNavigationRelevantData& Data) const
{
}

FBox ASimpleStatic::GetNavigationBounds() const
{
	return GetComponentsBoundingBox();
}

void ASimpleStatic::BeginPlay()
{
	Super::BeginPlay();
}

void ASimpleStatic::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
