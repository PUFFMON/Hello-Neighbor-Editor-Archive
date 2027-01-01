#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

UActionComponent::UActionComponent()
{
	bWantsBeginPlay = false;
	PrimaryComponentTick.bCanEverTick = false;
}

void UActionComponent::MakeAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	OnAction.ExecuteIfBound(pActor, pComponent);
}
