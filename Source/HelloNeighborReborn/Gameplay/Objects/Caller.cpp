// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Caller.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ACaller::ACaller()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ACaller::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	if (Elevator && Elevator->GetElectricComponent()->IsElectricityExists())
	{
		Elevator->Call(Floor);
	}
}

void ACaller::BeginPlay()
{
	Super::BeginPlay();
}

void ACaller::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
