#include "HelloNeighborReborn.h"
#include "HelloNeighborRebornGameMode.h"
#include "Analytics.h"
#include "Interfaces/IAnalyticsProvider.h"
#include "Framework/FlatStatics.h"
#include "Framework/GraphicSettings.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

FString AHelloNeighborRebornGameMode::s_LoadName;

AHelloNeighborRebornGameMode::AHelloNeighborRebornGameMode()
	: m_pGraphicSettings(nullptr)
	, m_bInvertMouseY(false)
	, m_fSensivityMouse(1.0f)
{
}

void AHelloNeighborRebornGameMode::BeginPlay()
{
	Super::BeginPlay();
	m_pGraphicSettings = NewObject<UGraphicSettings>();
	// (the Google Analytics plugin the original configures is not part of the project: then there is no provider, which
	// the original build does not check)
	TSharedPtr<IAnalyticsProvider> Provider = FAnalytics::Get().GetDefaultConfiguredProvider();
	if (Provider.IsValid())
	{
		Provider->StartSession();
	}
	m_nState = 0;
	m_nRestoreCount = -1;
	m_fTime = -60.0f;
	m_bAutoRestore = true;
}

float AHelloNeighborRebornGameMode::GetSensivityMouse()
{
	return m_fSensivityMouse;
}

void AHelloNeighborRebornGameMode::SetSensivityMouse(float Value)
{
	m_fSensivityMouse = FMath::Clamp(Value, 0.0f, 2.0f);
}

void AHelloNeighborRebornGameMode::InvertMouseY(bool Invert)
{
	m_bInvertMouseY = Invert;
}

bool AHelloNeighborRebornGameMode::IsInvertMouseY()
{
	return m_bInvertMouseY;
}

void AHelloNeighborRebornGameMode::LoadGame(const FString& Name)
{
	s_LoadName = Name;
	GetWorld()->GetFirstPlayerController()->RestartLevel();
}

void AHelloNeighborRebornGameMode::LoadGameName(const FString& Name)
{
	s_LoadName = Name;
}

// Objects in the player's or the Neighbor's hands or in the inventory, or in no-visibility volumes, stay where they are
void AHelloNeighborRebornGameMode::RestoreLevel()
{
	OnRestoreLevel.Broadcast();
	for (TGameObjectIterator<AFlatActor> It; It; ++It)
	{
		AFlatActor* pFlat = *It;
		if (pFlat->IsActorInitialized() && pFlat->HasActorBegunPlay())
		{
			pFlat->RefreshGameData();
			if (pFlat->GetFlatComponent()->m_bDestroyOnRestore)
			{
				pFlat->Destroy();
			}
			else if (pFlat->GetFlatComponent()->Restore == EFlatRestore::FR_Always
				&& pFlat->GetFlatComponent()->Mode != EFlatMode::FM_Inventory
				&& pFlat->GetFlatComponent()->Mode != EFlatMode::FM_HumanHand
				&& pFlat->GetFlatComponent()->Mode != EFlatMode::FM_SosedHand
				&& pFlat->GetFlatComponent()->Mode != EFlatMode::FM_SosedBelt
				&& !ALogicVolume::Check(EVolumeType::VT_NoVisible, pFlat->GetCenter()))
			{
				pFlat->GetHelperComponent()->TransformSet(0, true);
			}
		}
	}
	m_nRestoreCount++;
}

// The first Tick after LoadGame reads the saved game: the number of objects, then for each its name and the state its
// helper component wrote (the placement slots and the state of its components); the level then restores. Otherwise
// the level restores itself when the player was caught.
void AHelloNeighborRebornGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (s_LoadName.Len() > 0)
	{
		FString FileName = s_LoadName;
		s_LoadName = TEXT("");
		TArray<uint8> Data;
		if (FFileHelper::LoadFileToArray(Data, *FileName))
		{
			FMemoryReader Reader(Data, true);
			Reader.Seek(0);
			int32 nCount;
			Reader << nCount;
			TArray<FString> readNames;
			for (int32 i = 0; i < nCount; i++)
			{
				FString name;
				Reader << name;
				check(readNames.Find(name) < 0);
				readNames.Add(name);
				AFlatActor* pObject = UFlatStatics::FindActor(name);

				check(pObject != NULL);
				pObject->GetHelperComponent()->ReadState(Reader);
			}
			RestoreLevel();
		}
	}
	else
	{
		m_fTime += DeltaSeconds;
		AHuman* pHuman = AHuman::FindHuman();
		if (pHuman && pHuman->IsDead() && m_bAutoRestore)
		{
			RestoreLevel();
		}
	}
}

void AHelloNeighborRebornGameMode::Save(const FString& Path)
{
	FBufferArchive Ar;
	int32 nCount = 0;
	for (TGameObjectIterator<AFlatActor> It; It; ++It)
	{
		if (It->IsActorInitialized() && !It->GetFlatComponent()->m_bDestroyOnRestore)
		{
			nCount++;
		}
	}
	Ar << nCount;
	for (TGameObjectIterator<AFlatActor> It; It; ++It)
	{
		if (It->IsActorInitialized() && !It->GetFlatComponent()->m_bDestroyOnRestore)
		{
			FString Name = It->GetFName().ToString();
			Ar << Name;
			It->GetHelperComponent()->WriteState(Ar);
		}
	}
	FFileHelper::SaveArrayToFile(Ar, *Path);
	Ar.FlushCache();
	Ar.Empty();
}

bool AHelloNeighborRebornGameMode::IsAutoRestore()
{
	return m_bAutoRestore;
}

void AHelloNeighborRebornGameMode::SetAutoRestore(bool bAutoRestore)
{
	m_bAutoRestore = bAutoRestore;
}
