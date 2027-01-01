// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bath.h"
#include "Framework/Util.h"

ABath::ABath()
{
	m_eWaterTapState = ETumblerState::TUMBLER_OFF;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Static;
}

void ABath::SetWaterTapState(ETumblerState State, ACharacter* Character)
{
	m_eWaterTapState = State;
	OnChangeWaterTapState(State);
}
