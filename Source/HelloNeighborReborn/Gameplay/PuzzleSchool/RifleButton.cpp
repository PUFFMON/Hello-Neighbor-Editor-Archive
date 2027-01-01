// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/RifleButton.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/PuzzleSchool/RifleScoreboard.h"
#include "Gameplay/PuzzleSchool/RifleTube.h"

ARifleButton::ARifleButton()
{
	Back1Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Back1Zone"));
	Back1Zone->AttachTo(RootComponent);
	Back1Zone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Back1Zone->SetCollisionResponseToChannel(ECC_Human, ECR_Overlap);
	Back1Zone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);

	Back2Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Back2Zone"));
	Back2Zone->AttachTo(RootComponent);
	Back2Zone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Back2Zone->SetCollisionResponseToChannel(ECC_Human, ECR_Overlap);
	Back2Zone->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	ElectricComponent->bLocalElectricity = false;

	ElectricComponent->OnTurnOn.BindUObject(this, &ARifleButton::OnTurnOn);
	ElectricComponent->OnTurnOff.BindUObject(this, &ARifleButton::OnTurnOff);
}

void ARifleButton::BeginPlay()
{
	Super::BeginPlay();
	State = RBS_Idle;
	Scoreboard = nullptr;
	for (const AElectric* Parent : ElectricComponent->ElectricParents)
	{
		if (!Parent)
		{
			continue;
		}
		for (AElectric* Child : Parent->ElectricComponent->ElectricChilds)
		{
			Scoreboard = Cast<ARifleScoreboard>(Child);
			if (Scoreboard)
			{
				return;
			}
		}
	}
}

void ARifleButton::OnTurnOn()
{
	State = RBS_Pause;
	SpawnIndex = 0;
	Time = 2.0f;
	if (Scoreboard)
	{
		Scoreboard->SetScore(0);
	}
}

void ARifleButton::OnTurnOff()
{
	State = RBS_Idle;
	ElectricComponent->bLocalElectricity = false;
}

void ARifleButton::GiveAward()
{
	ARifleTube* Tube = Scoreboard ? FindFirstActor<ARifleTube>() : nullptr;
	if (!Tube)
	{
		return;
	}

	const FRoundAward* Best = nullptr;
	for (const FRoundAward& Award : Awards)
	{
		if (Scoreboard->Score >= Award.MinScore && (!Best || Award.MinScore > Best->MinScore))
		{
			Best = &Award;
		}
	}
	if (Best)
	{
		Tube->GiveAward(Best->AwardClass);
	}
}

void ARifleButton::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == RBS_Pause)
	{
		// Waits until all targets of the round are gone
		while (Cockshots.Num() > 0)
		{
			if (Cockshots[0] && Cockshots[0]->IsValidLowLevel() && !Cockshots[0]->IsPendingKill())
			{
				return;
			}
			Cockshots.RemoveAt(0);
		}

		Time -= DeltaSeconds;
		if (Time <= 0.0f)
		{
			State = RBS_Spawn;
			if (Round >= Rounds.Num())
			{
				State = RBS_Idle;
				ElectricComponent->bLocalElectricity = false;
				ElectricComponent->Update();
				GiveAward();
			}
		}
	}
	else if (State == RBS_Spawn)
	{
		if (SpawnIndex >= Rounds[Round].Spawns.Num())
		{
			Time = 2.0f;
			++Round;
			State = RBS_Pause;
			return;
		}

		const FRoundSpawn& Spawn = Rounds[Round].Spawns[SpawnIndex];
		Time += DeltaSeconds;
		if (Time >= Spawn.PauseTime)
		{
			Time = 0.0f;
			if (ACockshot* Cockshot = GetWorld()->SpawnActor<ACockshot>(Spawn.CockshotClass))
			{
				Cockshot->MoveData = Spawn.MoveData;
				Cockshot->ElectricComponent->Connect(this);
				Cockshot->ElectricComponent->bLocalElectricity = true;
				Cockshot->ElectricComponent->Update();
				Cockshots.Add(Cockshot);
				Cockshot->FlatComponent->Restore = EFlatRestore::FR_Default;
			}
			++SpawnIndex;
		}
	}
}
