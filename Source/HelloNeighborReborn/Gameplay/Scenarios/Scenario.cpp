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

	m_pHuman = AHuman::FindHuman();
	m_pSosed = ASosed::FindSosed();
}

void AScenario::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AScenario::Start()
{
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
