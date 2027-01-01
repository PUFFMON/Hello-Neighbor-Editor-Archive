// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ACaller::ACaller()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Static;

	ActionComponent->OnAction.BindUObject(this, &ACaller::OnAction);
}

void ACaller::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	if (Elevator && Elevator->ElectricComponent->IsPowered())
	{
		Elevator->MoveTo(Floor);
	}
}
