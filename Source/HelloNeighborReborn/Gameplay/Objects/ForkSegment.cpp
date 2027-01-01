// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/ForkSegment.h"

AForkSegment::AForkSegment()
{
	PrimaryActorTick.bCanEverTick = true;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;
	SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereComponent->SetSphereRadius(10.0f);
	SphereComponent->SetSimulatePhysics(true);
	SphereComponent->SetCanEverAffectNavigation(false);
	SphereComponent->SetCollisionObjectType(ECC_PhysicsBody);
	SphereComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Vehicle, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Destructible, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);

	ConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("ConstraintComponent"));
}
