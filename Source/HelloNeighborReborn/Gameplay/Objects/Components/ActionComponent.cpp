// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

UActionComponent::UActionComponent()
{
	bWantsBeginPlay = false;
	PrimaryComponentTick.bCanEverTick = false;
}

void UActionComponent::Execute(AActor* User, UPrimitiveComponent* HitComponent)
{
	OnAction.ExecuteIfBound(User, HitComponent);
}
