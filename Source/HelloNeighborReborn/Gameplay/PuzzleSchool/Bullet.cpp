#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Bullet.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ABullet::ABullet()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABullet::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}