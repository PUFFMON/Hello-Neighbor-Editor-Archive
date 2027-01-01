// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"

UInteractiveComponent::UInteractiveComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	Type = EInteractiveType::IT_HandleOnly;
	bInteract = false;

}

void UInteractiveComponent::BeginPlay()
{
	Super::BeginPlay();

	SetInteract(nullptr, bInteract);
	bDefaultInteract = bInteract;
}

void UInteractiveComponent::SetInteract(AActor* User, bool bNewInteract)
{
	if (bInteract == bNewInteract)
	{
		return;
	}

	if (bNewInteract)
	{
		const EFlatMode FlatMode = CastChecked<AFlatActor>(GetOwner())->FlatComponent->Mode;
		const bool bInHand = FlatMode == EFlatMode::FM_HandleHuman || FlatMode == EFlatMode::FM_HandleSosed;

		if (Type == EInteractiveType::IT_Independent
			|| (Type == EInteractiveType::IT_HandleOnly && bInHand)
			|| (Type == EInteractiveType::IT_HandleAndInventory && (bInHand || FlatMode == EFlatMode::FM_Inventory)))
		{
			bInteract = true;
		}

		if (bInteract)
		{
			OnInteractOn.ExecuteIfBound(User);
		}
	}
	else
	{
		bInteract = false;
		OnInteractOff.ExecuteIfBound(User);
	}
}
