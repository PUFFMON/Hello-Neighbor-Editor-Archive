#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/SimpleStatic.h"
#include "AI/NavigationOctree.h"
#include "Gameplay/Sosed/Navigation/NavArea_Long.h"

ASimpleStatic::ASimpleStatic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
}

void ASimpleStatic::BeginPlay()
{
	Super::BeginPlay();
}

void ASimpleStatic::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ASimpleStatic::GetNavigationData(FNavigationRelevantData& Data) const
{
	Data.Modifiers.Add(FAreaNavModifier(GetComponentsBoundingBox(), FTransform::Identity, UNavArea_Long::StaticClass()));
}

FBox ASimpleStatic::GetNavigationBounds() const
{
	return GetComponentsBoundingBox();
}

bool ASimpleStatic::IsNavigationRelevant() const
{
	return true;
}