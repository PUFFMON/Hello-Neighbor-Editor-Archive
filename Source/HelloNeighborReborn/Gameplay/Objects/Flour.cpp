// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Flour.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

bool AFootPrint::IsScannerVisible(FScanResult& Result, ASosed* pSosed)
{
	if (!m_pParentActor->IsChangeState())
	{
		return false;
	}
	m_pParentActor->ChangeState(CS_CHANGE1);
	Result.m_fValue = m_pParentActor->GetSuspicion();
	Result.m_vPos = GetActorLocation();
	Result.m_eType = FScanResult::FOOTPRINT;
	Result.m_pObject = m_pParentActor;
	Result.m_vVisiblePoint = GetActorLocation();
	return true;
}

AFlour::AFlour()
{
	m_nMaxPoints = 10;
	m_nLimitFootPrints = 50;
	m_fStepPoints = 50.0f;
	m_pCharacter = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	SetIgnoreScanner(true);
}

void AFlour::BeginPlay()
{
	Super::BeginPlay();
}

void AFlour::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (m_nCurPoint < m_nMaxPoints && m_pCharacter && m_nLimitFootPrints > 0)
	{
		const FVector vPos = m_pCharacter->GetActorLocation() + FVector(0.0f, 0.0f, m_pCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * -0.9f);
		const FVector vLastPos = m_FootPrints.Num() == 0 ? GetActorLocation() : m_FootPrints.Last()->GetActorLocation();
		if (FVector::Dist(vLastPos, vPos) > m_fStepPoints)
		{
			AFootPrint* pFootPrint = GetWorld()->SpawnActor<AFootPrint>();
			pFootPrint->SetParentObject(this);
			pFootPrint->SetActorLocation(vPos);
			m_FootPrints.Add(pFootPrint);
			--m_nLimitFootPrints;
			++m_nCurPoint;
			if (!IsChangeState())
			{
				ChangeState(CS_CHANGE1);
			}
			DrawDebugBox(GetWorld(), vPos, FVector(10.0f, 10.0f, 10.0f), FColor::Red, false, 10.0f);
		}
	}
}

void AFlour::BeginDestroy()
{
	Super::BeginDestroy();
	m_FootPrints.Empty();
}

void AFlour::RefreshGameData()
{
	AHuman* pHuman = Cast<AHuman>(m_pCharacter);
	if (pHuman)
	{
		pHuman->SetFlour(nullptr);
	}
	m_FootPrints.Empty();
	ResetPutFootPrint();
	if (m_nLimitFootPrints < 1)
	{
		Destroy();
	}
}

void AFlour::ResetPutFootPrint()
{
	m_nCurPoint = m_nMaxPoints;
	m_pCharacter = nullptr;
}

FVector AFlour::GetPosLastFootPrint() const
{
	FVector vPos = GetActorLocation();
	if (m_FootPrints.Num() > 0)
	{
		vPos = m_FootPrints.Last()->GetActorLocation();
	}
	return vPos;
}

void AFlour::BeginOverlapCharacter(ACharacter* Character)
{
	if (AHuman* pHuman = Cast<AHuman>(m_pCharacter))
	{
		pHuman->SetFlour(nullptr);
	}
	ResetPutFootPrint();
}

void AFlour::EndOverlapCharacter(ACharacter* Character)
{
	m_nCurPoint = 0;
	m_pCharacter = Character;
	if (AHuman* pHuman = Cast<AHuman>(Character))
	{
		pHuman->SetFlour(this);
	}
}
