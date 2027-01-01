#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ADrink::ADrink()
{
	PrimaryActorTick.bCanEverTick = false;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	bHypnotic = false;
}

void ADrink::BeginPlay()
{
	Super::BeginPlay();
	HealtyMaterial = StaticMeshComponent->StaticMesh->GetMaterial(0);
	SetHypnotic(bHypnotic);
}


void ADrink::SetHypnotic(bool bNewHypnotic)
{
	bHypnotic = bNewHypnotic;
	for (int32 i = 0; i < StaticMeshComponent->GetNumMaterials(); i++)
	{
		StaticMeshComponent->SetMaterial(i, bHypnotic ? PoisonMaterial : HealtyMaterial);
	}
}