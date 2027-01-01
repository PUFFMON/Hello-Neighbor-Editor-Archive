#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Hypnotic.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AHypnotic::AHypnotic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &AHypnotic::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AHypnotic::BeginPlay()
{
	Super::BeginPlay();
}

void AHypnotic::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool AHypnotic::OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	ADrink* pDrink = Cast<ADrink>(pTarget);
	if (pDrink)
	{
		pDrink->SetHypnotic(true);
		FlatComponent->SetMode(EFlatMode::FM_Delete);
		return true;
	}
	return false;
}