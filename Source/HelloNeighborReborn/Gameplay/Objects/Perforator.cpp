#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Perforator.h"
#include "Gameplay/Objects/Wall.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

APerforator::APerforator()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &APerforator::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void APerforator::BeginPlay()
{
	Super::BeginPlay();
}

void APerforator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool APerforator::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	AWall* pWall = Cast<AWall>(pFlat);
	if (pWall && pWall->FlatComponent->Mode == EFlatMode::FM_Hold)
	{
		FVector Location = pActor->GetActorLocation();
		pWall->Drill((pWall->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() - Location).GetSafeNormal());
	}
	return false;
}
