// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Electric.h"

UElectricComponent::UElectricComponent()
{
	m_bGenerator = false;
	bLocalElectricity = true;
	m_bHasElectricity = false;
	m_bBreakElectricity = false;
	PrimaryComponentTick.bCanEverTick = false;
}

static UElectricComponent* GetElectric(AActor* pActor)
{
	return pActor ? pActor->FindComponentByClass<UElectricComponent>() : nullptr;
}

void UElectricComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UElectricComponent::ConnectTo(AElectric* pElectricActor)
{
	if (!m_ConnectTo.Contains(pElectricActor))
	{
		GetElectric(pElectricActor)->m_Links.AddUnique(Cast<AElectric>(GetOwner()));
		m_ConnectTo.AddUnique(pElectricActor);
		if (GetOwner()->IsActorInitialized())
		{
			UpdateConnections();
		}
	}
}

void UElectricComponent::DisconnectFrom(AElectric* pElectricActor)
{
	if (m_ConnectTo.Contains(pElectricActor))
	{
		GetElectric(pElectricActor)->m_Links.Remove(Cast<AElectric>(GetOwner()));
		m_ConnectTo.Remove(pElectricActor);
		if (GetOwner()->IsActorInitialized())
		{
			UpdateConnections();
		}
	}
}

bool UElectricComponent::IsGlobalElectricityExists()
{
	if (m_bGenerator)
	{
		return true;
	}
	for (int32 i = 0; i < m_ConnectTo.Num(); ++i)
	{
		UElectricComponent* pComponent = GetElectric(m_ConnectTo[i]);
		if (pComponent && pComponent->bLocalElectricity && pComponent->IsGlobalElectricityExists())
		{
			return true;
		}
	}
	return false;
}

bool UElectricComponent::IsElectricityExists()
{
	return bLocalElectricity && IsGlobalElectricityExists();
}

void UElectricComponent::SetLocalElectricity(bool _localElectricity)
{
	bLocalElectricity = _localElectricity;
}

void UElectricComponent::SetLocalElectricityNow(bool _localElectricity)
{
	bLocalElectricity = _localElectricity;
}

#if WITH_EDITOR
void UElectricComponent::PreEditChange(UProperty* e)
{
	if (e)
	{
		AElectric* pOwner = Cast<AElectric>(GetOwner());
		if (e->GetFName() == TEXT("m_ConnectTo"))
		{
			for (AElectric* pElectric : m_ConnectTo)
			{
				if (pElectric)
				{
					GetElectric(pElectric)->m_Links.Remove(pOwner);
				}
			}
		}
		else if (e->GetFName() == TEXT("m_Links"))
		{
			for (AElectric* pElectric : m_Links)
			{
				if (pElectric)
				{
					GetElectric(pElectric)->m_ConnectTo.Remove(pOwner);
				}
			}
		}
	}
	Super::PreEditChange(e);
}

void UElectricComponent::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property)
	{
		AElectric* pOwner = Cast<AElectric>(GetOwner());
		if (e.Property->GetFName() == TEXT("m_ConnectTo"))
		{
			for (AElectric* pElectric : m_ConnectTo)
			{
				if (pElectric)
				{
					GetElectric(pElectric)->m_Links.AddUnique(pOwner);
				}
			}
		}
		else if (e.Property->GetFName() == TEXT("m_Links"))
		{
			for (AElectric* pElectric : m_Links)
			{
				if (pElectric)
				{
					GetElectric(pElectric)->m_ConnectTo.AddUnique(pOwner);
				}
			}
		}
	}
	Super::PostEditChangeProperty(e);
}
#endif

void UElectricComponent::SetGenerator(bool bGenerator)
{
	m_bGenerator = bGenerator;
}

bool UElectricComponent::HasElectricity() const
{
	return !m_bBreakElectricity && m_bHasElectricity;
}

void UElectricComponent::BreakElectricity(bool bBreak)
{
	m_bBreakElectricity = bBreak;
	UpdateConnections();
}

AElectric* UElectricComponent::GetBreakElectricityObject() const
{
	for (AElectric* pElectricActor : m_ConnectTo)
	{
		if (pElectricActor && pElectricActor->IsBreakElectricity())
		{
			return pElectricActor;
		}
	}
	return nullptr;
}

void UElectricComponent::UpdateConnections()
{
	if (m_bGenerator)
	{
		m_bHasElectricity = true;
		return;
	}
	m_bHasElectricity = false;
	for (AElectric* pElectricActor : m_ConnectTo)
	{
		if (pElectricActor)
		{
			m_bHasElectricity |= pElectricActor->HasElectricity();
		}
	}
}
