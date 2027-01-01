#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AWashStand::AWashStand()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &AWashStand::OnAction);
}

void AWashStand::BeginPlay()
{
	Super::BeginPlay();
	if (FlatComponent->Type == EFlatType::FT_Static)
	{
		StaticMeshComponent->SetCanEverAffectNavigation(true);
	}
}

void AWashStand::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AWashStand::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	EventAction(pActor, pComponent);
}
