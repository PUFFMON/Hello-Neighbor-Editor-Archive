// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Electric.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

AElectric::AElectric()
	: m_bHumanChangeState(false)
{
	ElectricComponent = CreateDefaultSubobject<UElectricComponent>(TEXT("ElectricComponent"));
}

void AElectric::BeginPlay()
{
	Super::BeginPlay();
}

void AElectric::RefreshGameData()
{
	Super::RefreshGameData();
	m_bHumanChangeState = false;
}

bool AElectric::FindChangeBulbs(TArray<ABulb*>& ListBulbs)
{
	for (AElectric* pObject : ElectricComponent->m_Links)
	{
		if (pObject && pObject->GetElectricComponent()->IsGlobalElectricityExists())
		{
			if (ABulb* pBulb = Cast<ABulb>(pObject))
			{
				ListBulbs.Add(pBulb);
			}
			pObject->FindChangeBulbs(ListBulbs);
		}
	}
	return false;
}

AFlatActor* AElectric::FindChangeActor() const
{
	for (AElectric* pObject : ElectricComponent->m_ConnectTo)
	{
		if (pObject)
		{
			if (pObject->IsChangeState())
			{
				return pObject;
			}
			if (AFlatActor* pObj = pObject->FindChangeActor())
			{
				return pObj;
			}
		}
	}
	return nullptr;
}

AFlatActor* AElectric::FindHumanChangeActor() const
{
	for (AElectric* pObject : ElectricComponent->m_ConnectTo)
	{
		if (pObject)
		{
			if (pObject->IsHumanChangeState())
			{
				return pObject;
			}
			if (AFlatActor* pObj = pObject->FindHumanChangeActor())
			{
				return pObj;
			}
		}
	}
	return nullptr;
}

void AElectric::ChangeConnection()
{
	ElectricComponent->UpdateConnections();
	OnChangeConnection();
	for (AElectric* pElectricActor : ElectricComponent->m_Links)
	{
		if (pElectricActor)
		{
			pElectricActor->ChangeConnection();
		}
	}
}

void AElectric::ConnectTo(AElectric* pElectricActor)
{
	if (pElectricActor)
	{
		ElectricComponent->ConnectTo(pElectricActor);
	}
}

void AElectric::DisconnectFrom(AElectric* pElectricActor)
{
	if (pElectricActor)
	{
		ElectricComponent->DisconnectFrom(pElectricActor);
	}
}

void AElectric::BreakElectricity(bool bBreak)
{
	ElectricComponent->BreakElectricity(bBreak);
}

bool AElectric::IsBreakElectricity() const
{
	return ElectricComponent->IsBreakElectricity();
}

AElectric* AElectric::GetBreakElectricityObject() const
{
	return ElectricComponent->GetBreakElectricityObject();
}

void AElectric::UpdateConnections()
{
	ElectricComponent->UpdateConnections();
}

bool AElectric::IsGenerator() const
{
	return ElectricComponent->m_bGenerator;
}

void AElectric::SetGenerator(bool Generator)
{
	ElectricComponent->SetGenerator(Generator);
}

bool AElectric::HasElectricity() const
{
	return ElectricComponent->HasElectricity();
}

void AElectric::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AElectric::PostBeginPlay()
{
	if (ElectricComponent->m_bGenerator)
	{
		ChangeConnection();
	}
}
