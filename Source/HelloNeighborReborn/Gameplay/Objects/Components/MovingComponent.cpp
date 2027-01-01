// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/MovingComponent.h"

UMovingComponent::UMovingComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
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

void UMovingComponent::SetMovingState(EMovingState State)
{
	if (m_eState != State)
	{
		m_eState = State;
	}
}
