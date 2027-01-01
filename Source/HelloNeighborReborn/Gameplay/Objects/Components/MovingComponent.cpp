#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/MovingComponent.h"

UMovingComponent::UMovingComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
}

void UMovingComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UMovingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

EMovingState UMovingComponent::GetMovingState() const
{
	return (EMovingState)m_nMovingState;
}

void UMovingComponent::SetMovingState(EMovingState State)
{
	if ((int32)State != m_nMovingState)
	{
		m_nMovingState = (int32)State;
	}
}
