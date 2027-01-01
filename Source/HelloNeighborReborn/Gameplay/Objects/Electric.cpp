#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Electric.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

AElectric::AElectric()
	: m_bByHuman(false)
{
	ElectricComponent = CreateDefaultSubobject<UElectricComponent>(TEXT("ElectricComponent"));
}

void AElectric::BeginPlay()
{
	Super::BeginPlay();
}

void AElectric::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AElectric::RefreshGameData()
{
	Super::RefreshGameData();
	m_bByHuman = false;
}

void AElectric::PostBeginPlay()
{
	if (IsGenerator())
	{
		ChangeConnection();
	}
}

void AElectric::ChangeConnection()
{
	ElectricComponent->UpdateElectricity();
	OnChangeConnection();
	for (AElectric* pElectric : ElectricComponent->m_Links)
	{
		if (pElectric)
		{
			pElectric->ChangeConnection();
		}
	}
}

void AElectric::BlockElectricity(bool bBlock)
{
	ElectricComponent->m_bBlocked = bBlock;
	ElectricComponent->UpdateElectricity();
}

void AElectric::Connect(AElectric* pElectric)
{
	if (pElectric)
	{
		ElectricComponent->Connect(pElectric);
	}
}

AElectric* AElectric::FindChanged()
{
	for (AElectric* pElectric : ElectricComponent->m_ConnectTo)
	{
		if (pElectric)
		{
			if (pElectric->m_nChangeStates != 0)
			{
				return pElectric;
			}
			AElectric* pChanged = pElectric->FindChanged();
			if (pChanged)
			{
				return pChanged;
			}
		}
	}
	return nullptr;
}

AElectric* AElectric::FindBlocked()
{
	for (AElectric* pElectric : ElectricComponent->m_ConnectTo)
	{
		if (pElectric && pElectric->ElectricComponent->m_bBlocked)
		{
			return pElectric;
		}
	}
	return nullptr;
}

AElectric* AElectric::FindNotifier()
{
	for (AElectric* pElectric : ElectricComponent->m_ConnectTo)
	{
		if (pElectric)
		{
			if (pElectric->m_bByHuman)
			{
				return pElectric;
			}
			AElectric* pNotifier = pElectric->FindNotifier();
			if (pNotifier)
			{
				return pNotifier;
			}
		}
	}
	return nullptr;
}

bool AElectric::HasElectricity() const
{
	return !ElectricComponent->m_bBlocked && ElectricComponent->m_bElectricity;
}

bool AElectric::IsGenerator() const
{
	return ElectricComponent->m_bGenerator;
}

void AElectric::SetGenerator(bool Generator)
{
	ElectricComponent->m_bGenerator = Generator;
}
