// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/ScenarioDream1.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Tasks/BehaviourTasks.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "HelloNeighborRebornGameMode.h"

AScenarioDream1::AScenarioDream1()
{
}

void AScenarioDream1::BeginPlay()
{
	Super::BeginPlay();
	State = 0;
	for (AFlatActor* Item : RestoreObjects)
	{
		if (Item)
		{
			Item->HelperComponent->OnSaveState.Broadcast(0);
		}
	}
}

void AScenarioDream1::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Caught in the dream: it starts again
	if (State == 1 && Human && Human->Mode == HM_Caught && Human->CaughtState == 2)
	{
		const AHelloNeighborRebornGameMode* GameMode = GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>();
		if (GameMode && !GameMode->bCanAutoRound)
		{
			Human->ResetRound();
			Start();
		}
	}
}

void AScenarioDream1::StartScenario()
{
	if (!Human || !Sosed)
	{
		return;
	}

	for (AFlatActor* Item : RestoreObjects)
	{
		if (Item)
		{
			Item->HelperComponent->OnLoadState.Broadcast(0, true);
		}
	}
	if (AHelloNeighborRebornGameMode* GameMode = GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>())
	{
		GameMode->bCanAutoRound = false;
	}
	if (FSosedTask* Task = Sosed->RootTask->ClearAndSet(new FFindHumanInDreamTask(Sosed)))
	{
		Task->bAutoRemove = true;
	}
	SetWeather(0);

	for (APoint* Point : SosedSearch::GetActors<APoint>())
	{
		if (Point->Type != EPointType::PT_Empty)
		{
			continue;
		}
		if (Point->GetName() == TEXT("PointDreamFirstPerson"))
		{
			Human->GetCharacterMovement()->DisableMovement();
			Human->SetActorRelativeLocation(Point->GetActorLocation());
			if (Human->GetController())
			{
				Human->GetController()->SetControlRotation(Point->GetActorRotation());
			}
			Human->GetCharacterMovement()->SetDefaultMovementMode();
		}
		else if (Point->GetName() == TEXT("PointDreamSosed"))
		{
			Sosed->TeleportTo(Point->GetActorLocation(), Point->GetActorRotation());
		}
	}
	State = 1;
}
