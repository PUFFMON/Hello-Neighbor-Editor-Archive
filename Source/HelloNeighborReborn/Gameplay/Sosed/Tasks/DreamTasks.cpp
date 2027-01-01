// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/BehaviourTasks.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Sosed/Sosed.h"
#include "HelloNeighborRebornGameMode.h"
#include "UMG/Inventory.h"

FFindHumanInDreamTask::FFindHumanInDreamTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("FindHumanInDream"))
	, State(0)
	, Time(0.0f)
	, bAttacked(0)
	, HandItem(nullptr)
{
}

void FFindHumanInDreamTask::Start()
{
	AHuman* Human = Sosed->Human;
	if (Items.Num() == 0 && UInventory::Instance)
	{
		for (int32 Slot = 0; Slot < 4; ++Slot)
		{
			AFlatActor* Item = UInventory::Instance->Items.IsValidIndex(Slot) ? UInventory::Instance->Items[Slot] : nullptr;
			if (Item)
			{
				UInventory::Instance->RemoveItem(Item);
				Item->FlatComponent->SetMode(EFlatMode::FM_Delete);
			}
			Items.Add(Item);
		}
	}

	HandItem = Human ? Human->LeftHandleComponent->Item : nullptr;
	if (HandItem)
	{
		Human->LeftHandleComponent->Release(false, -1);
		HandItem->FlatComponent->SetMode(EFlatMode::FM_Delete);
	}

	Set(new FAnimTask(Sosed, Sosed->Animations.CountTime, 5, true));
}

void FFindHumanInDreamTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);
	const AHuman* Human = Sosed->Human;
	if (!Current() || !Human)
	{
		return;
	}

	switch (State)
	{
	case 0:
		if (IsCurrentDone())
		{
			Sosed->SetYaw(Sosed->GetActorRotation().Yaw + 90.0f);
			Set(new FLookAroundTask(Sosed, 3.5f));
			State = 1;
		}
		break;

	case 1:
		if (IsCurrentDone())
		{
			if (Human->Mode == HM_Cupboard || Human->Mode == HM_Bed)
			{
				Set(new FMoveDirTask(Sosed, Sosed->GetActorLocation() + FVector(500.0f, 0.0f, 0.0f)));
				Time = 2.0f;
				State = 3;
			}
			else
			{
				Set(new FAttackTask(Sosed));
				State = 2;
			}
		}
		if (!bAttacked && Sosed->Sight == SS_Seen)
		{
			Set(new FAttackTask(Sosed));
			bAttacked = 1;
			State = 2;
		}
		break;

	case 3:
		Time -= DeltaSeconds;
		if (Time < 0.0f)
		{
			if (APlayerController* PlayerController = Cast<APlayerController>(Human->GetController()))
			{
				PlayerController->PlayerCameraManager->StartCameraFade(0.0f, 1.0f, 2.0f, FLinearColor::White, true, true);
			}
			State = 4;
			Time = 2.5f;
		}
		break;

	case 4:
		Time -= DeltaSeconds;
		if (Time <= 0.0f)
		{
			// The new round deletes this task, so nothing may come after it
			State = 5;
			if (AHelloNeighborRebornGameMode* GameMode = Sosed->GetWorld()->GetAuthGameMode<AHelloNeighborRebornGameMode>())
			{
				GameMode->bCanAutoRound = true;
				GameMode->NextRound();
			}
		}
		break;
	}
}
