// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Scenarios/Scenario.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/Sosed/Traps.h"

FString AHelloNeighborRebornGameMode::PendingLoad;

AHelloNeighborRebornGameMode::AHelloNeighborRebornGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHelloNeighborRebornGameMode::BeginPlay()
{
	Super::BeginPlay();
	Human = AHuman::Get();
	DreamState = 0;
	RoundCount = -1;
	Time = -60.0f;
	bCanAutoRound = true;
}

void AHelloNeighborRebornGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!PendingLoad.IsEmpty())
	{
		const FString Filename = PendingLoad;
		PendingLoad.Empty();
		LoadGame(Filename);
		return;
	}

	Time += DeltaSeconds;
	if (Human && Human->Mode == HM_Caught && Human->CaughtState == 2 && bCanAutoRound)
	{
		NextRound();
	}
}

void AHelloNeighborRebornGameMode::StartDream(int32 DreamIndex)
{
	RoundCount = -1;
	Time = 0.0f;
	DreamState = DreamIndex;
	for (AScenario* Scenario : SosedSearch::GetActors<AScenario>())
	{
		if (Scenario->DreamIndex == DreamIndex)
		{
			Scenario->Start();
			return;
		}
	}
}

void AHelloNeighborRebornGameMode::NextRound()
{
	OnResetRound.Broadcast();
	if (ATraps* Traps = ATraps::Get())
	{
		Traps->NextRound();
	}

	++RoundCount;
	if (DreamState < 1 && (RoundCount >= 2 || Time >= 300.0f))
	{
		StartDream(1);
	}
	else if (DreamState == 1 && (RoundCount >= 5 || Time >= 300.0f))
	{
		StartDream(2);
	}
}

FString AHelloNeighborRebornGameMode::GetSaveFilename()
{
	return FPaths::GameSavedDir() + TEXT("save.dat");
}

void AHelloNeighborRebornGameMode::SaveGame(const FString& Filename)
{
	TArray<AFlatActor*> Items;
	for (AFlatActor* Item : SosedSearch::GetActors<AFlatActor>())
	{
		if (Item->FlatComponent->Restore == EFlatRestore::FR_Never)
		{
			Items.Add(Item);
		}
	}

	TArray<uint8> Data;
	FMemoryWriter Ar(Data, true);
	int32 Count = Items.Num();
	Ar << Count;
	for (AFlatActor* Item : Items)
	{
		FString Name = Item->GetName();
		Ar << Name;
		Item->HelperComponent->OnSaveGame.Broadcast(Ar);
	}
	FFileHelper::SaveArrayToFile(Data, *Filename);
}

void AHelloNeighborRebornGameMode::LoadGame(const FString& Filename)
{
	TArray<uint8> Data;
	if (!FFileHelper::LoadFileToArray(Data, *Filename))
	{
		return;
	}

	FMemoryReader Ar(Data, true);
	int32 Count = 0;
	Ar << Count;
	for (int32 Index = 0; Index < Count; ++Index)
	{
		FString Name;
		Ar << Name;

		AFlatActor* Found = nullptr;
		for (AFlatActor* Item : SosedSearch::GetActors<AFlatActor>())
		{
			if (Item->GetName() == Name)
			{
				Found = Item;
				break;
			}
		}
		if (!Found)
		{
			// The sizes are not in the file, so the rest can not be read. The original does not check this.
			break;
		}
		Found->HelperComponent->OnLoadGame.Broadcast(Ar);
	}
	NextRound();
}
