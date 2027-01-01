// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

UInteractiveComponent::UInteractiveComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	Type = EInteractiveType::IT_HandleOnly;
	bInteract = false;
	if (AFlatActor* pActor = Cast<AFlatActor>(GetOwner()))
	{
		pActor->FlatComponent->OnWillChangeModeDelegate.AddUObject(this, &UInteractiveComponent::OnChangeMode);
	}
}

void UInteractiveComponent::BeginPlay()
{
	Super::BeginPlay();
	SetInteract(nullptr, bInteract);
}

void UInteractiveComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UInteractiveComponent::SetInteract(AActor* pInteractMaker, bool interact)
{
	if (bInteract == interact)
	{
		return;
	}
	if (interact)
	{
		const EFlatMode mode = GetFlatActor()->FlatComponent->Mode;
		switch (Type)
		{
		case EInteractiveType::IT_HandleOnly:
			bInteract = mode == EFlatMode::FM_HumanHand || mode == EFlatMode::FM_SosedHand;
			break;
		case EInteractiveType::IT_HandleAndInventory:
			bInteract = mode == EFlatMode::FM_HumanHand || mode == EFlatMode::FM_SosedHand || mode == EFlatMode::FM_Inventory;
			break;
		case EInteractiveType::IT_Independent:
		case EInteractiveType::IT_PressOnly:
			bInteract = true;
			break;
		}
		if (bInteract)
		{
			OnInteractBeginDelegate.ExecuteIfBound(pInteractMaker);
		}
	}
	else
	{
		bInteract = false;
		OnInteractEndDelegate.ExecuteIfBound(pInteractMaker);
	}
}

AFlatActor* UInteractiveComponent::GetFlatActor()
{
	return Cast<AFlatActor>(GetOwner());
}

void UInteractiveComponent::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
	if (!bInteract)
	{
		return;
	}
	const bool bInHand = newMode == EFlatMode::FM_HumanHand || newMode == EFlatMode::FM_SosedHand;
	bool bStop = false;
	switch (Type)
	{
	case EInteractiveType::IT_HandleOnly:
	case EInteractiveType::IT_PressOnly:
		bStop = !bInHand;
		break;
	case EInteractiveType::IT_HandleAndInventory:
		bStop = !bInHand && newMode != EFlatMode::FM_Inventory;
		break;
	default:
		break;
	}
	if (bStop)
	{
		bInteract = false;
		OnInteractEndDelegate.ExecuteIfBound(nullptr);
	}
}
