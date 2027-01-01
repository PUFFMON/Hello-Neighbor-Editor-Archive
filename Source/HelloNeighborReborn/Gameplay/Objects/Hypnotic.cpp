// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Hypnotic.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

AHypnotic::AHypnotic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &AHypnotic::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

bool AHypnotic::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (ADrink* pDrink = Cast<ADrink>(pTarget))
	{
		pDrink->SetHypnotic(true);
		FlatComponent->SetMode(EFlatMode::FM_Delete);
		return true;
	}
	return false;
}

void AHypnotic::BeginPlay()
{
	Super::BeginPlay();
}

void AHypnotic::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
