// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Perforator.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Wall.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

APerforator::APerforator()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &APerforator::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

bool APerforator::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	AWall* pWall = Cast<AWall>(pTarget);
	if (pWall && pApplyMaker && pWall->GetFlatComponent()->Mode == EFlatMode::FM_Hold)
	{
		// Pushes the wall away along its shortest side.
		const FVector Size = pWall->GetPrimitiveComponent()->Bounds.GetBox().GetSize();
		const FVector Delta = pWall->GetCenter() - pApplyMaker->GetActorLocation();
		pWall->Eject(Size.X < Size.Y ? FVector(FMath::Sign(Delta.X), 0.0f, 0.0f) : FVector(0.0f, FMath::Sign(Delta.Y), 0.0f));
	}
	return false;
}

void APerforator::BeginPlay()
{
	Super::BeginPlay();
}

void APerforator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
