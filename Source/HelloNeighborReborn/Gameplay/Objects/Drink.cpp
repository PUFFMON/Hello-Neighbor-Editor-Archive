// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Drink.h"
#include "Framework/Util.h"

ADrink::ADrink()
{
	bHypnotic = false;
	PrimaryActorTick.bCanEverTick = false;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ADrink::BeginPlay()
{
	Super::BeginPlay();
	if (StaticMeshComponent->GetStaticMesh())
	{
		HealtyMaterial = StaticMeshComponent->GetStaticMesh()->GetMaterial(0);
	}
	SetHypnotic(bHypnotic);
}

void ADrink::SetHypnotic(bool hypnotic)
{
	bHypnotic = hypnotic;
	for (int32 i = 0; i < StaticMeshComponent->GetNumMaterials(); ++i)
	{
		StaticMeshComponent->SetMaterial(i, bHypnotic ? PoisonMaterial : HealtyMaterial);
	}
}
