#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ACaller::ACaller()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ACaller::OnAction);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ACaller::BeginPlay()
{
	Super::BeginPlay();
}

void ACaller::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ACaller::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (Elevator)
	{
		UElectricComponent* pElectric = Elevator->GetElectricComponent();
		if (pElectric->m_bEnabled && pElectric->IsGenerator())
		{
			Elevator->Call(Floor);
		}
	}
}