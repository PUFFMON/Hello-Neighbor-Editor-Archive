// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/SimpleStatic.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "AI/NavigationModifier.h"
#include "AI/NavigationOctree.h"

ASimpleStatic::ASimpleStatic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
}

void ASimpleStatic::GetNavigationData(FNavigationRelevantData& Data) const
{
	Data.Modifiers.Add(FAreaNavModifier(GetComponentsBoundingBox(false), FTransform::Identity, UNavArea_Long::StaticClass()));
}

FBox ASimpleStatic::GetNavigationBounds() const
{
	return GetComponentsBoundingBox(false);
}
