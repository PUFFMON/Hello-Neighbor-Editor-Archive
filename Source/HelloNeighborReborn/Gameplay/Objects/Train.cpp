// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Train.h"

ATrain::ATrain()
{
	m_eMoveState = ETrainMove::TM_STOP;
	m_fWaitTimeCloseDoor = 5.0f;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	RootComponent = StaticMesh;
}

// The game saves nothing for trains.
void ATrain::Load(const FJsonObject* pJsonObject)
{
}

void ATrain::Save(FJsonObject* pJsonObject) const
{
}

void ATrain::SetMoveState(ETrainMove State, ACharacter* Character)
{
	if (State != m_eMoveState)
	{
		m_eMoveState = State;
		OnChangeMoveState(State);
	}
}

void ATrain::SetTrainState(ETrainState State, ACharacter* Character)
{
	if (State != m_eTrainState)
	{
		m_eTrainState = State;
		OnChangeTrainState(State);
	}
}
