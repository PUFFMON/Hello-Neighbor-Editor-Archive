// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Electric.h"

UElectricComponent::UElectricComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = false;
	bGenerator = false;
	bLocalElectricity = true;
}

void UElectricComponent::BeginPlay()
{
	Super::BeginPlay();

	Restore();
	bDefaultLocalElectricity = bLocalElectricity;
}

UElectricComponent* UElectricComponent::Find(const AActor* Actor)
{
	return Actor ? Actor->FindComponentByClass<UElectricComponent>() : nullptr;
}

bool UElectricComponent::HasPower() const
{
	if (bGenerator)
	{
		return true;
	}
	for (AElectric* Parent : ElectricParents)
	{
		const UElectricComponent* ParentComponent = Find(Parent);
		if (ParentComponent && ParentComponent->IsPowered())
		{
			return true;
		}
	}
	return false;
}

bool UElectricComponent::IsPowered() const
{
	return bLocalElectricity && HasPower();
}

void UElectricComponent::Update()
{
	if (IsPowered())
	{
		if (!OnTurnOn.ExecuteIfBound())
		{
			OnSetOn.ExecuteIfBound();
		}
	}
	else if (!OnTurnOff.ExecuteIfBound())
	{
		OnSetOff.ExecuteIfBound();
	}

	for (AElectric* Child : ElectricChilds)
	{
		UElectricComponent* ChildComponent = Find(Child);
		if (ChildComponent)
		{
			ChildComponent->Update();
		}
	}
}

void UElectricComponent::Restore()
{
	if (IsPowered())
	{
		OnSetOn.ExecuteIfBound();
	}
	else
	{
		OnSetOff.ExecuteIfBound();
	}

	for (AElectric* Child : ElectricChilds)
	{
		UElectricComponent* ChildComponent = Find(Child);
		if (ChildComponent)
		{
			ChildComponent->Restore();
		}
	}
}

void UElectricComponent::Connect(AElectric* Parent)
{
	if (ElectricParents.Contains(Parent))
	{
		return;
	}
	Find(Parent)->ElectricChilds.AddUnique(Cast<AElectric>(GetOwner()));
	ElectricParents.AddUnique(Parent);
	if (GetOwner()->IsActorInitialized())
	{
		Update();
	}
}

void UElectricComponent::Disconnect(AElectric* Parent)
{
	if (!ElectricParents.Contains(Parent))
	{
		return;
	}
	Find(Parent)->ElectricChilds.Remove(Cast<AElectric>(GetOwner()));
	ElectricParents.Remove(Parent);
	if (GetOwner()->IsActorInitialized())
	{
		Update();
	}
}
