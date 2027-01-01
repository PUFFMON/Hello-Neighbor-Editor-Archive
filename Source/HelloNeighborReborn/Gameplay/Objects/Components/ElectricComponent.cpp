#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

UElectricComponent::UElectricComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = false;
	m_bGenerator = false;
	m_bEnabled = true;
	m_bElectricity = false;
	m_bBlocked = false;
	if (GetOwner())
	{
		UHelperComponent* pHelper = Cast<AFlatActor>(GetOwner())->GetHelperComponent();
		pHelper->OnTransformSave.AddUObject(this, &UElectricComponent::OnTransformSave);
		pHelper->OnTransformSet.AddUObject(this, &UElectricComponent::OnTransformSet);
		pHelper->OnTransformCheck.AddUObject(this, &UElectricComponent::OnTransformCheck);
		pHelper->OnWriteState.AddUObject(this, &UElectricComponent::OnWriteState);
		pHelper->OnReadState.AddUObject(this, &UElectricComponent::OnReadState);
	}
}

void UElectricComponent::BeginPlay()
{
	Super::BeginPlay();
	m_bSavedEnabled[0] = m_bEnabled;
}

void UElectricComponent::UpdateElectricity()
{
	if (m_bGenerator)
	{
		m_bElectricity = true;
		return;
	}
	m_bElectricity = false;
	for (AElectric* pElectric : m_ConnectTo)
	{
		if (pElectric)
		{
			m_bElectricity |= pElectric->HasElectricity();
		}
	}
}

bool UElectricComponent::IsGenerator()
{
	if (m_bGenerator)
	{
		return true;
	}
	for (int32 i = 0; i < m_ConnectTo.Num(); i++)
	{
		if (m_ConnectTo[i])
		{
			UElectricComponent* pElectric = m_ConnectTo[i]->GetElectricComponent();
			if (pElectric->m_bEnabled && pElectric->IsGenerator())
			{
				return true;
			}
		}
	}
	return false;
}

bool UElectricComponent::IsElectricity()
{
	return m_bEnabled && IsGenerator();
}

void UElectricComponent::Connect(AElectric* pElectric)
{
	if (m_ConnectTo.Find(pElectric) < 0)
	{
		pElectric->GetElectricComponent()->m_Links.AddUnique(Cast<AElectric>(GetOwner()));
		m_ConnectTo.AddUnique(pElectric);
		if (GetOwner()->IsActorInitialized())
		{
			UpdateElectricity();
		}
	}
}

void UElectricComponent::Disconnect(AElectric* pElectric)
{
	if (m_ConnectTo.Find(pElectric) >= 0)
	{
		pElectric->GetElectricComponent()->m_Links.Remove(Cast<AElectric>(GetOwner()));
		m_ConnectTo.Remove(pElectric);
		if (GetOwner()->IsActorInitialized())
		{
			UpdateElectricity();
		}
	}
}

void UElectricComponent::SetLight(bool bOn)
{
	m_bEnabled = bOn;
}

void UElectricComponent::SetLightOn(bool bOn)
{
	m_bEnabled = bOn;
}

void UElectricComponent::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = m_bSavedEnabled[Index] == m_bEnabled;
	}
}

void UElectricComponent::OnTransformSave(int32 Index)
{
	m_bSavedEnabled[Index] = m_bEnabled;
}

void UElectricComponent::OnTransformSet(int32 Index, bool bInstant)
{
	if (bInstant)
	{
		m_bEnabled = m_bSavedEnabled[Index];
	}
	else
	{
		m_bEnabled = m_bSavedEnabled[Index];
	}
}

void UElectricComponent::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedEnabled[i];
	}
}

void UElectricComponent::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		Ar << m_bSavedEnabled[i];
	}
}
