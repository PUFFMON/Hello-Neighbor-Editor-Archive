#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

UInteractiveComponent::UInteractiveComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	Type = EInteractiveType::IT_HandleOnly;
	bInteract = false;
	if (GetOwner())
	{
		UHelperComponent* pHelper = Cast<AFlatActor>(GetOwner())->GetHelperComponent();
		pHelper->OnTransformSave.AddUObject(this, &UInteractiveComponent::OnTransformSave);
		pHelper->OnTransformSet.AddUObject(this, &UInteractiveComponent::OnTransformSet);
		pHelper->OnTransformCheck.AddUObject(this, &UInteractiveComponent::OnTransformCheck);
		pHelper->OnWriteState.AddUObject(this, &UInteractiveComponent::OnWriteState);
		pHelper->OnReadState.AddUObject(this, &UInteractiveComponent::OnReadState);
		Cast<AFlatActor>(GetOwner())->FlatComponent->OnModeSet.AddUObject(this, &UInteractiveComponent::OnChangeMode);
	}
}

void UInteractiveComponent::BeginPlay()
{
	Super::BeginPlay();
	SetIsInteract(nullptr, bInteract);
	m_bSavedInteract[0] = bInteract;
}

void UInteractiveComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UInteractiveComponent::SetIsInteract(AActor* pActor, bool bNewInteract)
{
	if (bInteract == bNewInteract)
	{
		return;
	}
	if (!bNewInteract)
	{
		bInteract = false;
		OnInteractEnd.ExecuteIfBound(pActor);
		return;
	}
	EFlatMode Mode = Cast<AFlatActor>(GetOwner())->FlatComponent->Mode;
	switch (Type)
	{
	case EInteractiveType::IT_HandleOnly:
		if (Mode == EFlatMode::FM_HumanHand || Mode == EFlatMode::FM_SosedHand)
		{
			bInteract = true;
		}
		break;
	case EInteractiveType::IT_HandleAndInventory:
		if (Mode == EFlatMode::FM_HumanHand || Mode == EFlatMode::FM_SosedHand || Mode == EFlatMode::FM_SosedBelt || Mode == EFlatMode::FM_Inventory)
		{
			bInteract = true;
		}
		break;
	case EInteractiveType::IT_Independent:
	case EInteractiveType::IT_PressOnly:
		bInteract = true;
		break;
	}
	if (bInteract)
	{
		OnInteract.ExecuteIfBound(pActor);
	}
}

void UInteractiveComponent::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (bInteract)
	{
		switch (Type)
		{
		case EInteractiveType::IT_HandleOnly:
		case EInteractiveType::IT_PressOnly:
			if (NewMode == EFlatMode::FM_HumanHand || NewMode == EFlatMode::FM_SosedHand)
			{
				return;
			}
			break;
		case EInteractiveType::IT_HandleAndInventory:
			if (NewMode == EFlatMode::FM_HumanHand || NewMode == EFlatMode::FM_SosedHand || NewMode == EFlatMode::FM_SosedBelt || NewMode == EFlatMode::FM_Inventory)
			{
				return;
			}
			break;
		default:
			return;
		}
		bInteract = false;
		OnInteractEnd.ExecuteIfBound(nullptr);
	}
}

void UInteractiveComponent::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_bSavedInteract[Index] == bInteract;
	}
}

void UInteractiveComponent::OnTransformSave(int32 Index)
{
	m_bSavedInteract[Index] = bInteract;
}

void UInteractiveComponent::OnTransformSet(int32 Index, bool bInstant)
{
	SetIsInteract(nullptr, m_bSavedInteract[Index]);
}

void UInteractiveComponent::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedInteract[i];
	}
}

void UInteractiveComponent::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedInteract[i];
	}
}