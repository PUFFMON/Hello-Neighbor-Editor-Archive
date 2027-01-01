#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/Scenario2.h"
#include "Matinee/InterpData.h"
#include "HelloNeighborRebornGameMode.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Label.h"
#include "Gameplay/Point.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Behaviors/BehDemo.h"
#include "UMG/Inventory.h"

AScenario2::AScenario2()
{
	m_nState = 0;
}

void AScenario2::BeginPlay()
{
	Super::BeginPlay();
}

void AScenario2::Destroyed()
{
	Super::Destroyed();

	if (m_pHuman && m_pHuman->IsValidLowLevel() && !m_pHuman->IsPendingKill() && m_bStarted)
	{
		Data.Matine1->OnStop.RemoveDynamic(this, &AScenario2::OnMatineeEnd);
		Data.Matine2->OnStop.RemoveDynamic(this, &AScenario2::OnMatineeEnd);
		Data.Matine2Part2->OnStop.RemoveDynamic(this, &AScenario2::OnMatineeEnd);
		Data.Matine3->OnStop.RemoveDynamic(this, &AScenario2::OnMatineeEnd);
		Data.MatineCupboard->OnStop.RemoveDynamic(this, &AScenario2::OnCupboardMatineeEnd);
		Data.MatineEye->OnStop.RemoveDynamic(this, &AScenario2::OnMatineeEnd);
		Data.MatineeHurlOut->OnStop.RemoveDynamic(this, &AScenario2::OnMatineeEnd);
		m_pHuman->OnActionPressed.Remove(m_hAction);
	}
}

void AScenario2::NotifyStart()
{
	Data.Matine1->OnStop.AddDynamic(this, &AScenario2::OnMatineeEnd);
	Data.Matine2->OnStop.AddDynamic(this, &AScenario2::OnMatineeEnd);
	Data.Matine2Part2->OnStop.AddDynamic(this, &AScenario2::OnMatineeEnd);
	Data.Matine3->OnStop.AddDynamic(this, &AScenario2::OnMatineeEnd);
	Data.MatineCupboard->OnStop.AddDynamic(this, &AScenario2::OnCupboardMatineeEnd);
	Data.MatineEye->OnStop.AddDynamic(this, &AScenario2::OnMatineeEnd);
	Data.MatineeHurlOut->OnStop.AddDynamic(this, &AScenario2::OnMatineeEnd);
	Data.LabelRun->SetActorHiddenInGame(true);
	for (int32 i = 0; i < Data.HideObjects.Num(); i++)
	{
		Data.HideObjects[i]->SetActorHiddenInGame(true);
	}
	m_hAction = m_pHuman->OnActionPressed.AddUObject(this, &AScenario2::OnActionPressed);
	UFlatStatics::PlayMatinee(Data.Matine1, Data.MatineCamera);
	m_nState = 1;
	m_nSosedState = 0;
	GetGameMode()->SetAutoRestore(false);
	SosedTutorial();
}

void AScenario2::OnActionPressed(bool& bTaken)
{
	if (!bTaken)
	{
		AMatineeActor* pMatinee;
		if (m_nState == 1)
		{
			pMatinee = Data.Matine1;
		}
		else if (m_nState == 2)
		{
			pMatinee = Data.Matine2;
		}
		else if (m_nState == 4)
		{
			pMatinee = Data.Matine2Part2;
		}
		else if (m_nState == 5)
		{
			pMatinee = Data.Matine3;
		}
		else if (m_nState == 9)
		{
			pMatinee = Data.MatineEye;
		}
		else
		{
			return;
		}
		pMatinee->SetPosition(pMatinee->MatineeData->InterpLength, false);
		bTaken = true;
	}
}

void AScenario2::OnCupboardMatineeEnd()
{
	Data.Cupboard->SetActorHiddenInGame(false);
}

void AScenario2::OnMatineeEnd()
{
	if (m_nState == 1)
	{
		UFlatStatics::PlayMatinee(Data.Matine2, Data.MatineCamera);
		m_nState = 2;
	}
	else if (m_nState == 2)
	{
		UFlatStatics::HideMatinee(Data.MatineCamera, true);
		Data.LabelRun->SetActorHiddenInGame(false);
		m_nState = 3;
	}
	else if (m_nState == 4)
	{
		UFlatStatics::PlayMatinee(Data.Matine3, Data.MatineCamera);
		Data.Cupboard->SetActorHiddenInGame(true);
		m_nState = 5;
	}
	else if (m_nState == 5)
	{
		for (int32 i = 0; i < Data.HideObjects.Num(); i++)
		{
			Data.HideObjects[i]->SetActorHiddenInGame(false);
		}
		UFlatStatics::HideMatinee(Data.MatineCamera, false);
		// standing at the point before the cupboard, looking its way
		m_pHuman->SetActorLocation(Data.PreCupboardPoint->GetActorLocation() + FVector(0.0f, 0.0f, m_pHuman->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
		m_pHuman->GetCharacterMovement()->Velocity = FVector::ZeroVector;
		m_pHuman->GetCharacterMovement()->Deactivate();
		m_pHuman->GetCharacterMovement()->Activate();
		m_pHuman->Controller->SetControlRotation(FRotator(0.0f, Data.PreCupboardPoint->GetActorRotation().Yaw, 0.0f));
		Data.MatineCupboard->SetPosition(0.0f, false);
		Data.MatineCupboard->Play();
		m_nState = 6;
		m_fTime = 1.0f;
		// the Neighbor walks by: to the point before the cupboard, a look around, out at the exit point
		m_pSosed->SetState(ENeighborState::NS_TUTORIAL);
		TArray<FDemoTask> Tasks;
		FDemoTask Task;
		Task.m_pActor = Data.PreCupboardPoint;
		Task.m_fTimeTask = 0.0f;
		Task.m_eType = ETypeTask::MOVE;
		Tasks.Add(Task);
		Task.m_pActor = NULL;
		Task.m_fTimeTask = 0.0f;
		Task.m_eType = ETypeTask::LOOKAROUND;
		Tasks.Add(Task);
		Task.m_pActor = Data.ExitPoint;
		Task.m_fTimeTask = 0.0f;
		Task.m_eType = ETypeTask::MOVE;
		Tasks.Add(Task);
		UBehDemo* pDemo = InsertBehavior<UBehDemo>(NULL, NULL);
		pDemo->InitTasks(Tasks);
		pDemo->m_bAttack = true;
	}
	else if (m_nState == 9)
	{
		UFlatStatics::HideMatinee(Data.MatineCamera, false);
		m_pSosed->SetActorHiddenInGame(false);
		SosedAttack(true);
		m_nState = 10;
	}
	else if (m_nState == 12)
	{
		UFlatStatics::HideMatinee(Data.MatineCamera, false);
		m_pHuman->SetFear(true);
		Destroy();
		GetGameMode()->RestoreLevel();
	}
}

void AScenario2::Skip()
{
	UFlatStatics::HideMatinee(Data.MatineCamera, false);
	m_pHuman->SetFear(true);
	Destroy();
	GetGameMode()->RestoreLevel();
}

void AScenario2::SosedAttack(bool bTeleport)
{
	if (bTeleport)
	{
		m_pSosed->SetActorLocation(Data.ExitPoint->GetActorLocation() + FVector(0.0f, 0.0f, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	}
	m_pSosed->SetState(ENeighborState::NS_ATTACK);
	m_nSosedState = 5;
}

void AScenario2::SosedTutorial()
{
	m_pSosed->SetState(ENeighborState::NS_TUTORIAL);
	TArray<FDemoTask> Tasks;
	FDemoTask Task;
	Task.m_pActor = NULL;
	Task.m_fTimeTask = MAX_flt;
	Task.m_eType = ETypeTask::WAIT;
	Tasks.Add(Task);
	InsertBehavior<UBehDemo>(NULL, NULL)->InitTasks(Tasks);
}

void AScenario2::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_nSosedState == 2)
	{
		if (m_pSosed->m_nHumanZone)
		{
			m_pSosed->SetState(ENeighborState::NS_ATTACK);
			m_nSosedState = 5;
		}
	}
	else if (m_nSosedState == 3)
	{
		// (nothing sets 3) the behavior is not kept: its exit code is read through a null pointer
		UBehavior* pBehavior = NULL;
		m_pSosed->GetBehavior();
		if (pBehavior->m_eExitCode != UNKNOWN_CODE)
		{
			m_nSosedState = 4;
		}
	}
	else if (m_nSosedState == 5 && m_pHuman->IsDead())
	{
		if (m_nState == 10)
		{
			m_nState = 12;
			m_pHuman->SetFear(false);
		}
		else if (m_nState != 12)
		{
			// caught while hiding: the objects back at their places, the cupboard closed again, the Neighbor gone
			UInventory* pInventory = UInventory::GetInventory(m_pHuman);
			AFlatActor* pItem = pInventory->Retrieve(NULL);
			if (pItem)
			{
				pItem->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
				pItem->GetHelperComponent()->TransformSet(0, true);
			}
			for (int32 i = 0; i < 4; i++)
			{
				pItem = pInventory->GetItem(i);
				if (pItem)
				{
					pInventory->RestoreSlot(pItem);
					pItem->GetFlatComponent()->SetMode(EFlatMode::FM_Free);
					pItem->GetHelperComponent()->TransformSet(0, true);
				}
			}
			for (int32 i = 0; i < Data.HideObjects.Num(); i++)
			{
				Data.HideObjects[i]->SetActorHiddenInGame(true);
			}
			m_pSosed->Rebuild();
			m_nSosedState = 0;
			m_pHuman->Reborn();
			Data.Cupboard->SetActorHiddenInGame(true);
			Data.Matine3->SetPosition(0.0f, false);
			UFlatStatics::PlayMatinee(Data.Matine3, Data.MatineCamera);
			m_nState = 5;
			SosedTutorial();
		}
	}

	if (m_nState == 3)
	{
		if (Data.VolumeWalking->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
		{
			Data.LabelRun->SetActorHiddenInGame(true);
			UFlatStatics::PlayMatinee(Data.Matine2Part2, Data.MatineCamera);
			m_nState = 4;
		}
	}
	else if (m_nState == 6)
	{
		m_fTime -= DeltaSeconds;
		if (m_pHuman->GetState() == 2 && (m_nSosedState == 0 || m_nSosedState == 2))
		{
			if (m_nSosedState == 0)
			{
				m_nSosedState = 2;
			}
			m_nState = 7;
		}
		else if (m_fTime > 0.0f || m_nSosedState != 0)
		{
			if ((Data.VolumeAttack->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()) ||
				Data.VolumeEye->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation())) &&
				m_nSosedState != 5)
			{
				SosedAttack(true);
			}
		}
		else
		{
			m_nSosedState = 2;
		}
	}
	else if (m_nState == 7)
	{
		if (m_pHuman->GetState() != 2)
		{
			Data.MatineTease->SetPosition(0.0f, false);
			Data.MatineTease->Play();
			m_nState = 8;
		}
	}
	else if (m_nState == 8)
	{
		if (Data.VolumeEye->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
		{
			UFlatStatics::PlayMatinee(Data.MatineEye, Data.MatineCamera);
			m_pSosed->SetActorHiddenInGame(true);
			m_nState = 9;
		}
		else if (Data.VolumeAttack->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()) &&
			(m_nSosedState == 0 || m_nSosedState == 4))
		{
			SosedAttack(true);
			m_nState = 11;
		}
	}
}
