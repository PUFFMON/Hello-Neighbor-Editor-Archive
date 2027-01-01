#include "HelloNeighborReborn.h"
#include "Matinee/MatineeActor.h"
#include "Gameplay/Scenarios/Scenario1.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Label.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Gameplay/Objects/Nail.h"
#include "Gameplay/Objects/Nailpuller.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/PuzzleSchool/TasksPaper.h"
#include "Gameplay/Raven.h"
#include "UMG/Inventory.h"

AScenario1::AScenario1()
{
	m_nState = 0;
}

void AScenario1::BeginPlay()
{
	Super::BeginPlay();
}

void AScenario1::NotifyStart()
{
	if (m_pHuman) m_pHuman->OnActionReleased.AddUObject(this, &AScenario1::OnHumanAction);
	if (Data.Matine1) Data.Matine1->OnStop.AddDynamic(this, &AScenario1::OnMatineeEnd);
	if (Data.Matine2) Data.Matine2->OnStop.AddDynamic(this, &AScenario1::OnMatineeEnd);
	if (Data.Matine3) Data.Matine3->OnStop.AddDynamic(this, &AScenario1::OnMatineeEnd);
	if (Data.Matine4) Data.Matine4->OnStop.AddDynamic(this, &AScenario1::OnMatineeEnd);
	if (Data.Matine5) Data.Matine5->OnStop.AddDynamic(this, &AScenario1::OnMatineeEnd);
	if (Data.Matine6) Data.Matine6->OnStop.AddDynamic(this, &AScenario1::OnMatineeEnd);
	if (Data.LabelCar) Data.LabelCar->SetActorHiddenInGame(true);
	if (Data.LabelStone) Data.LabelStone->SetActorHiddenInGame(true);
	if (Data.LabelRaven) Data.LabelRaven->SetActorHiddenInGame(true);
	if (Data.LabelLock) Data.LabelLock->SetActorHiddenInGame(true);
	if (Data.LabelNail) Data.LabelNail->SetActorHiddenInGame(true);
	if (Data.TasksPaper) Data.TasksPaper->SetActorHiddenInGame(true);
	if (Data.Raven) Data.Raven->SetActorHiddenInGame(true);
	if (Data.Stone) Data.Stone->GetFlatComponent()->SetMode(EFlatMode::FM_Delete);
	if (Data.Matine1 && Data.MatineCamera) UFlatStatics::PlayMatinee(Data.Matine1, Data.MatineCamera);
	m_nState = 1;
}

void AScenario1::OnHumanAction(bool& bTaken)
{
	if (!bTaken)
	{
		if (m_nState == 2)
		{
			bTaken = true;
			if (Data.LabelCar) Data.LabelCar->SetActorHiddenInGame(true);
			UFlatStatics::PlayMatinee(Data.Matine2, Data.MatineCamera);
			m_pHuman->SetFixRotation(false, 1, 0.0f);
			m_pHuman->SetFixRotation(false, 2, 0.0f);
			m_nState = 3;
		}
		else if (m_nState == 11)
		{
			bTaken = true;
			Data.Door->SetActorHiddenInGame(true);
			UFlatStatics::PlayMatinee(Data.Matine5, Data.MatineCamera);
			m_nState = 15;
		}
	}
}

void AScenario1::OnMatineeEnd()
{
	if (m_nState == 1)
	{
		UFlatStatics::HideMatinee(Data.MatineCamera, true);
		m_pHuman->GetCharacterMovement()->Deactivate();
		Data.LabelCar->SetActorHiddenInGame(false);
		m_pHuman->SetActorLocation(FVector(625.0f, 1114.0f, 65.0f));
		FRotator rView = m_pHuman->GetControlRotation();
		rView.Pitch = 0.0f;
		m_pHuman->Controller->SetControlRotation(rView);
		m_pHuman->SetFixRotation(true, 2, 80.0f);
		m_pHuman->SetFixRotation(true, 1, 20.0f);
		m_nState = 2;
	}
	else if (m_nState == 3)
	{
		UFlatStatics::HideMatinee(Data.MatineCamera, true);
		Data.TasksPaper->SetActorHiddenInGame(false);
		m_pHuman->SetActorLocation(FVector(783.0f, 1103.0f, 112.0f));
		m_nState = 4;
	}
	else if (m_nState == 5)
	{
		Data.Raven->SetActorHiddenInGame(false);
		Data.LabelRaven->SetActorHiddenInGame(false);
		UFlatStatics::HideMatinee(Data.MatineCamera, true);
		m_nState = 7;
	}
	else if (m_nState == 13)
	{
		UFlatStatics::HideMatinee(Data.MatineCamera, true);
		m_pHuman->GetCharacterMovement()->Deactivate();
		FRotator rView = m_pHuman->Controller->GetControlRotation();
		rView.Pitch = -50.0f;
		m_pHuman->Controller->SetControlRotation(rView);
		m_nState = 14;
	}
	else if (m_nState == 15)
	{
		Data.Door->SetActorHiddenInGame(false);
		UFlatStatics::HideMatinee(Data.MatineCamera, true);
		m_nState = 16;
	}
	else if (m_nState == 17)
	{
		ASosed::SkipTutorial(false);
		UGameplayStatics::OpenLevel(GetWorld(), TEXT("level_1"));
	}
}

void AScenario1::Skip()
{
	ASosed::SkipTutorial(true);
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("level_1"));
}

void AScenario1::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_nState == 4)
	{
		if (Data.VolumeStone->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
		{
			Data.LabelStone->SetActorHiddenInGame(false);
			Data.Stone->GetHelperComponent()->TransformSet(0, true);
			m_nState = 6;
		}
	}
	else if (m_nState == 6)
	{
		if (Data.Stone == UInventory::GetInventory(m_pHuman)->GetCurrentItem())
		{
			if (Data.LabelStone) Data.LabelStone->SetActorHiddenInGame(true);
			UFlatStatics::PlayMatinee(Data.Matine3, Data.MatineCamera);
			m_nState = 5;
		}
	}
	else if (m_nState == 7)
	{
		if (!Data.Raven->Key)
		{
			if (Data.LabelRaven) Data.LabelRaven->SetActorHiddenInGame(true);
			m_nState = 8;
		}
	}
	else if (m_nState == 8)
	{
		if (Data.Key == UInventory::GetInventory(m_pHuman)->GetCurrentItem())
		{
			Data.LabelLock->SetActorHiddenInGame(false);
			m_nState = 9;
		}
	}
	else if (m_nState == 9)
	{
		if (!Data.Lock->GetDoor())
		{
			m_fTime = 1.0f;
			if (Data.LabelLock) Data.LabelLock->SetActorHiddenInGame(true);
			m_nState = 12;
		}
	}
	else if (m_nState == 12)
	{
		m_fTime -= DeltaSeconds;
		if (m_fTime <= 0.0f)
		{
			UFlatStatics::PlayMatinee(Data.Matine4, Data.MatineCamera);
			m_nState = 13;
		}
	}
	else if (m_nState == 14)
	{
		if (Data.Crowbar == UInventory::GetInventory(m_pHuman)->GetCurrentItem())
		{
			Data.LabelNail->SetActorHiddenInGame(false);
			m_pHuman->GetCharacterMovement()->Activate();
			m_nState = 10;
		}
	}
	else if (m_nState == 10)
	{
		if (!Data.Nail->Board)
		{
			if (Data.LabelNail) Data.LabelNail->SetActorHiddenInGame(true);
			m_nState = 11;
		}
	}
	else if (m_nState == 16)
	{
		for (int32 i = 0; i < Data.MoveThings.Num(); i++)
		{
			if (Data.VolumeHouse->GetRootComponent()->Bounds.GetBox().IsInside(Data.MoveThings[i]->GetCenter()))
			{
				UFlatStatics::PlayMatinee(Data.Matine6, Data.MatineCamera);
				m_nState = 17;
			}
		}
	}
}
