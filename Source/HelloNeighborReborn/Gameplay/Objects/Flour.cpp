#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Flour.h"
#include "Gameplay/FootPrint.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AFlour::AFlour()
	: m_nMaxPoints(10)
	, m_nLimitFootPrints(50)
	, m_fStepPoints(50.0f)
	, m_pCharacter(nullptr)
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	m_bInSosedHand = true;
}

void AFlour::BeginDestroy()
{
	Super::BeginDestroy();
	m_FootPrints.Reset();
}

void AFlour::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nPoints < m_nMaxPoints && m_pCharacter && m_nLimitFootPrints > 0)
	{
		// the character's feet
		const FVector vFeet = m_pCharacter->GetActorLocation() + FVector(0.0f, 0.0f, m_pCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -0.9f);
		const FVector vLast = m_FootPrints.Num() == 0 ? GetActorLocation() : m_FootPrints.Last()->GetActorLocation();
		if (FVector::Dist(vLast, vFeet) > m_fStepPoints)
		{
			FActorSpawnParameters Params;
			AFootPrint* pFootPrint = GetWorld()->SpawnActor<AFootPrint>(Params);
			pFootPrint->m_pFlatActor = this;
			pFootPrint->SetActorLocation(vFeet);
			m_FootPrints.Add(pFootPrint);
			m_nLimitFootPrints--;
			m_nPoints++;
			if (m_nChangeStates == 0)
			{
				m_nChangeStates = 1;
			}
			// (the original draws a red debug box here, 10 x 10 x 10 for 10 seconds; nothing in its Shipping build)
		}
	}
}

void AFlour::RefreshGameData()
{
	// the character is out of it, the footprints forgotten
	if (m_pCharacter)
	{
		AHuman* pHuman = Cast<AHuman>(m_pCharacter);
		if (pHuman)
		{
			if (pHuman->m_pFlour)
			{
				pHuman->m_pFlour->m_nPoints = pHuman->m_pFlour->m_nMaxPoints;
				pHuman->m_pFlour->m_pCharacter = nullptr;
			}
			pHuman->m_pFlour = nullptr;
		}
	}
	m_FootPrints.Reset();
	m_nPoints = m_nMaxPoints;
	m_pCharacter = nullptr;
	if (m_nLimitFootPrints < 1)
	{
		Destroy();
	}
}

FVector AFlour::GetLastPoint()
{
	FVector vLocation = GetActorLocation();
	if (m_FootPrints.Num() > 0)
	{
		vLocation = m_FootPrints.Last()->GetActorLocation();
	}
	return vLocation;
}

// Into the flour: no footprints while in it
void AFlour::BeginOverlapCharacter(ACharacter* Character)
{
	if (m_pCharacter)
	{
		AHuman* pHuman = Cast<AHuman>(m_pCharacter);
		if (pHuman)
		{
			if (pHuman->m_pFlour)
			{
				pHuman->m_pFlour->m_nPoints = pHuman->m_pFlour->m_nMaxPoints;
				pHuman->m_pFlour->m_pCharacter = nullptr;
			}
			pHuman->m_pFlour = nullptr;
		}
	}
	m_nPoints = m_nMaxPoints;
	m_pCharacter = nullptr;
}

// Out of the flour: the footprints start
void AFlour::EndOverlapCharacter(ACharacter* Character)
{
	m_nPoints = 0;
	m_pCharacter = Character;
	AHuman* pHuman = Cast<AHuman>(Character);
	if (pHuman)
	{
		if (pHuman->m_pFlour)
		{
			pHuman->m_pFlour->m_nPoints = pHuman->m_pFlour->m_nMaxPoints;
			pHuman->m_pFlour->m_pCharacter = nullptr;
		}
		pHuman->m_pFlour = this;
	}
}
