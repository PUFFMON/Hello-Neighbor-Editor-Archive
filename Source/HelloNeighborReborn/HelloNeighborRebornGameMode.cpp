// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "HelloNeighborRebornGameMode.h"
#include "Analytics.h"
#include "Interfaces/IAnalyticsProvider.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Settings/GraphicSettings.h"
#include "Settings/RecoveryData.h"

AHelloNeighborRebornGameMode::AHelloNeighborRebornGameMode()
{
	m_pGraphicSettings = nullptr;
	m_pRecoveryData = nullptr;
	m_bInvertMouseY = false;
	m_fSensivityMouse = 1.0f;
	m_eDayMode = EDayMode::Day;
	m_eLanguage = ELanguage::Eng;
	m_bSaveCurrentLevel = true;
	m_bRandomDayMode = false;
}

void AHelloNeighborRebornGameMode::BeginPlay()
{
	Super::BeginPlay();
	m_pGraphicSettings = NewObject<UGraphicSettings>();
	m_pRecoveryData = NewObject<URecoveryData>();
	m_pRecoveryData->Init(this);
	TSharedPtr<IAnalyticsProvider> Provider = FAnalytics::Get().GetDefaultConfiguredProvider();
	if (Provider.IsValid())
	{
		Provider->StartSession();
	}
}

void AHelloNeighborRebornGameMode::Tick(float DeltaTime)
{
	if (m_pRecoveryData && !m_pRecoveryData->IsLoadObjects())
	{
		m_pRecoveryData->Load(GetWorld());
		m_pRecoveryData->PostLoad();
	}
	Super::Tick(DeltaTime);
	AHuman* pHuman = AHuman::FindHuman();
	if (pHuman && pHuman->IsDied())
	{
		Refresh();
	}
}

void AHelloNeighborRebornGameMode::Refresh()
{
	if (m_bRandomDayMode)
	{
		m_eDayMode = GetRandomDayMode();
	}
	OnRefreshDelegate.Broadcast();
	for (TObjectIterator<AFlatActor> it; it; ++it)
	{
		if (it->IsActorInitialized() && it->HasActorBegunPlay())
		{
			it->RefreshGameData();
			if (it->FlatComponent->bTemp)
			{
				it->Destroy();
			}
		}
	}
	if (m_bSaveCurrentLevel)
	{
		m_pRecoveryData->Save(GetWorld()->GetName(), FSaveParams());
	}
}

void AHelloNeighborRebornGameMode::SaveLevel(FSaveParams Param)
{
	m_pRecoveryData->Save(GetWorld()->GetName(), Param);
}

void AHelloNeighborRebornGameMode::OpenLevel(const FName& NameScene, bool SaveScene, FSaveParams Param)
{
	if (SaveScene)
	{
		SaveLevel(Param);
	}
	UGameplayStatics::OpenLevel(GetWorld(), NameScene);
}

void AHelloNeighborRebornGameMode::InvertMouseY(bool Invert)
{
	m_bInvertMouseY = Invert;
}

void AHelloNeighborRebornGameMode::SetSensivityMouse(float Value)
{
	m_fSensivityMouse = FMath::Clamp(Value, 0.5f, 2.0f);
}

EDayMode AHelloNeighborRebornGameMode::GetDayMode() const
{
	return m_eDayMode;
}

void AHelloNeighborRebornGameMode::SetDayMode(EDayMode Mode)
{
	m_eDayMode = Mode;
}

EDayMode AHelloNeighborRebornGameMode::GetRandomDayMode() const
{
	EDayMode Mode;
	do
	{
		Mode = (EDayMode)FMath::RandRange(0, 3);
	}
	while (Mode == m_eDayMode);
	return Mode;
}

void AHelloNeighborRebornGameMode::SetLanguage(ELanguage Language)
{
	m_eLanguage = Language;
}

void AHelloNeighborRebornGameMode::NewGame()
{
	m_pRecoveryData->DeleteSaveFile();
}

void AHelloNeighborRebornGameMode::SaveCurrentLevel(bool Save)
{
	m_bSaveCurrentLevel = Save;
}

void AHelloNeighborRebornGameMode::SetRandomDayMode(bool Random)
{
	m_bRandomDayMode = Random;
}
