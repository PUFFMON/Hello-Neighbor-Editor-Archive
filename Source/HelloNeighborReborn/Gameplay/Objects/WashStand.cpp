// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/WashStand.h"
#include "Framework/Util.h"

AWashStand::AWashStand()
{
	m_eWaterTapState = ETumblerState::TUMBLER_OFF;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
}

void AWashStand::BeginPlay()
{
	Super::BeginPlay();
	if (FlatComponent->Type == EFlatType::FT_Static)
	{
		StaticMeshComponent->SetCanEverAffectNavigation(true);
	}
}

void AWashStand::SetWaterTapState(ETumblerState State, ACharacter* Character)
{
	m_eWaterTapState = State;
	OnChangeWaterTapState(State);
}
