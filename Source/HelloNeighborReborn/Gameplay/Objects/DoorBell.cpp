// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/DoorBell.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ADoorBell::ADoorBell()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ADoorBell::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	if (HasElectricity())
	{
		PlaySound(Sound, true, true);
		Super::OnAction(pActionMaker, SpecialComponent);
	}
}
