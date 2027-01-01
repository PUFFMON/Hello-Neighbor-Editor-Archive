// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

UApplyComponent::UApplyComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = false;
}

bool UApplyComponent::Execute(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	return OnApply.IsBound() ? OnApply.Execute(User, HitActor, HitComponent) : false;
}
