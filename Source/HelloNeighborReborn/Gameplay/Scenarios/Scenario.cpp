#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/Scenario.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"

AScenario::AScenario()
{
	PrimaryActorTick.bCanEverTick = true;
	DreamIndex = -1;
}

void AScenario::BeginPlay()
{
	Super::BeginPlay();

	FindActors();
}

void AScenario::FindActors()
{
	if (!IsValid(m_pHuman) || m_pHuman->GetWorld() != GetWorld())
	{
		m_pHuman = nullptr;
		for (TActorIterator<AHuman> It(GetWorld()); It; ++It)
		{
			m_pHuman = *It;
			break;
		}
		if (!m_pHuman) m_pHuman = AHuman::FindHuman();
	}
	if (!IsValid(m_pSosed) || m_pSosed->GetWorld() != GetWorld())
	{
		m_pSosed = nullptr;
		for (TActorIterator<ASosed> It(GetWorld()); It; ++It)
		{
			m_pSosed = *It;
			break;
		}
		if (!m_pSosed) m_pSosed = ASosed::FindSosed();
	}
}

void AScenario::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AScenario::Start()
{
	FindActors();
	m_bStarted = true;
	NotifyStart();
}

void AScenario::OnFinishMatine(const FString& tag)
{
	NotifyFinish(tag);
}

void AScenario::Skip()
{
}

void AScenario::NotifyFinish(const FString& tag)
{
}

void AScenario::NotifyStart()
{
}

AHelloNeighborRebornGameMode* AScenario::GetGameMode()
{
	return Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
}
