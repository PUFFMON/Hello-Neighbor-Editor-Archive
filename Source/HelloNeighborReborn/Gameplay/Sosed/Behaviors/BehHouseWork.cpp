#include "HelloNeighborReborn.h"
#include "EngineUtils.h"
#include "Gameplay/Sosed/Behaviors/BehHouseWork.h"
#include "Matinee/MatineeActor.h"
#include "HelloNeighborRebornGameMode.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/ArmChair.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Firework.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Toilet.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

#include "Gameplay/Sosed/Behaviors/BehCheck.h"
#include "Gameplay/Sosed/Behaviors/BehDrink.h"
#include "Gameplay/Sosed/Behaviors/BehJerks.h"
#include "Gameplay/Sosed/Behaviors/BehPhone.h"
#include "Gameplay/Sosed/Behaviors/BehRestore.h"
#include "Gameplay/Sosed/Behaviors/BehRunning.h"
#include "Gameplay/Sosed/Behaviors/BehSleep.h"
#include "Gameplay/Sosed/Behaviors/BehStun.h"
#include "Gameplay/Sosed/Behaviors/BehToilet.h"
#include "Gameplay/Sosed/Behaviors/BehTV.h"
#include "Gameplay/Sosed/Behaviors/BehWashBody.h"
#include "Gameplay/Sosed/Behaviors/BehWashHands.h"

#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"

UBehHouseWork::UBehHouseWork()
	: m_nState(0), m_nTask(0), m_pObject(nullptr), m_nTrap(-1), m_pCurrentTask(NULL)
{
	m_strName = TEXT("BehHouseWork");
	m_eClassType = BEH_HOUSEWORK;
}

EBehaviorMode UBehHouseWork::GetSosedMode()
{
	return EBehaviorMode::BM_Idle;
}

void UBehHouseWork::OnStart()
{
	AHelloNeighborRebornGameMode* pGameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
	if (pGameMode)
	{
		pGameMode->SetAutoRestore(false);
	}
	m_hSeeHuman = m_pSosed->OnSeeHuman.AddUObject(this, &UBehHouseWork::OnVisibleHuman);
	m_pSosed->SetSpeed(m_pSosed->m_eIdleSpeed);
	m_pCurrentTask = m_pSosed->StartScanTask(this);
	if (m_pCurrentTask)
	{
		m_nState = 7;
	}
	else
	{
		m_nTask = SelectTask();
		m_nState = 0;
	}
	if (m_pSosed->ProtoData.HurlOut)
	{
		m_pSosed->ProtoData.HurlOut->OnStop.AddDynamic(this, &UBehHouseWork::OnMatineeEnd);
	}
}

void UBehHouseWork::OnDestroy()
{
	if (AHelloNeighborRebornGameMode* Mode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())) Mode->SetAutoRestore(true);
	if (IsValid(m_pHuman))
	{
		m_pHuman->SetFear(true);
		m_pHuman->SetActorHiddenInGame(false);
	}
	m_pSosed->OnSeeHuman.Remove(m_hSeeHuman);
	if (m_pSosed->ProtoData.HurlOut)
	{
		m_pSosed->ProtoData.HurlOut->OnStop.RemoveDynamic(this, &UBehHouseWork::OnMatineeEnd);
	}
}

void UBehHouseWork::OnTick(float DeltaTime)
{
	if (GetWorld() && GetWorld()->GetNetMode() != NM_Standalone && m_pSosed->RunningData.ActivateVolume)
	{
		for (TActorIterator<AHuman> It(GetWorld()); It; ++It)
		{
			if (It->GetController() && m_pSosed->RunningData.ActivateVolume->GetRootComponent()->Bounds.GetBox().IsInside(It->GetActorLocation()))
			{
				m_pHuman = *It;
				m_pSosed->m_pHuman = *It;
				break;
			}
		}
	}
	if (m_pHuman)
	{
		if (m_pSosed->RunningData.ActivateVolume && m_pSosed->RunningData.ActivateVolume->GetRootComponent()->Bounds.GetBox().IsInside(m_pHuman->GetActorLocation()))
		{
			CreateBehavior<UBehRunning>(this);
		}
		if (m_pHuman->IsDead() && m_nState != 6)
		{
			m_nState = 6;
			UFlatStatics::PlayMatinee(m_pSosed->ProtoData.HurlOut, m_pSosed->ProtoData.MatineeCamera);
			m_pHuman->SetFear(false);
			m_pHuman->SetActorHiddenInGame(true);
		}
	}
}

void UBehHouseWork::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 0:
		if (eExitCode == FAILED_CODE && m_ActiveObject.IsValid())
			m_FailedObjects.Add(m_ActiveObject, GetWorld()->GetTimeSeconds() + 60.0f);
		m_ActiveObject.Reset();
	case 7:
		if (m_pCurrentTask)
		{
			m_pSosed->RemoveScanTask(m_pCurrentTask);
			m_pCurrentTask = NULL;
		}
		m_pCurrentTask = m_pSosed->StartScanTask(this);
		if (m_pCurrentTask)
		{
			m_nState = 7;
			return;
		}
		m_nTask = SelectTask();
		m_nState = 0;
		break;
	case 1:
	{
		if (m_pSosed->m_nHumanZone > 1)
		{
			m_pSosed->SetState(ENeighborState::NS_ATTACK);
			break;
		}
		SetSosedSpeed(ESpeedCharacter::WALK);
		UBehCheck* pCheck = CreateBehavior<UBehCheck>(this);
		pCheck->m_vLocation = m_pHuman->GetActorLocation();
		m_nState = 2;
		break;
	}
	case 2:
		m_eExitCode = SUCCESS_CODE;
		m_pSosed->SetState(ENeighborState::NS_HUNT);
		break;
	case 5:
		TryRestore();
		break;
	}
}

bool UBehHouseWork::OnScanChanged(bool bInterrupt)
{
	if (bInterrupt)
	{
		m_pCurrentTask = m_pSosed->StartScanTask(this);
		if (m_pCurrentTask)
		{
			m_nState = 7;
		}
	}
	return true;
}

void UBehHouseWork::OnVisibleHuman(AHuman* pHuman)
{
	uint8 nZone = m_pSosed->m_nHumanZone;
	if (nZone == 3)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
		return;
	}
	if (m_nState == 0 || m_nState == 7)
	{
		if (nZone == 1)
		{
			SetSosedSpeed(ESpeedCharacter::WALK);
			UBehCheck* pCheck = CreateBehavior<UBehCheck>(this);
			pCheck->m_vLocation = m_pHuman->GetActorLocation();
			m_nState = 2;
			return;
		}
		if (nZone == 2)
		{
			m_pSosed->SetAngle((m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).ToOrientationRotator().Yaw);
			CreateBehavior<UBehWait>(this)->m_fTime = m_pSosed->Head.ConcentrateTime;
			m_nState = 1;
		}
	}
}

bool UBehHouseWork::CheckDanger()
{
	uint8 nZone = m_pSosed->m_nHumanZone;
	if (nZone == 1)
	{
		m_pSosed->SetSpeed(ESpeedCharacter::WALK);
		UBehCheck* pCheck = CreateBehavior<UBehCheck>(this);
		pCheck->m_vLocation = m_pHuman->GetActorLocation();
		m_nState = 2;
		return false;
	}
	if (nZone == 2)
	{
		m_pSosed->SetAngle((m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).ToOrientationRotator().Yaw);
		CreateBehavior<UBehWait>(this)->m_fTime = m_pSosed->Head.ConcentrateTime;
		m_nState = 1;
		return false;
	}
	if (nZone == 3)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
		return false;
	}
	return true;
}

bool UBehHouseWork::OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor)
{
	if (m_pSosed->m_bCanSee || Sound.Category == ESoundCategory::FSC_Danger)
	{
		if ((pActor && m_HeardObjects.Find(pActor) >= 0) || !m_pSosed->CalcHumanZone(FRotator::ZeroRotator, true))
		{
			if (pActor && m_HeardObjects.Find(pActor) >= 0)
			{
				return true;
			}
			m_pSosed->SetState(ENeighborState::NS_HUNT);
			InsertBehavior<UBehHunt>(NULL, NULL)->NotifyNoise(Sound, Location, pActor);
			if (!pActor)
			{
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
				m_nState = 2;
			}
			else
			{
				m_HeardObjects.Add(pActor);
				if (pActor->GetClass()->IsChildOf(AHandset::StaticClass()))
				{
					TryRestore();
				}
			}
		}
		else
		{
			m_eExitCode = SUCCESS_CODE;
			m_pSosed->SetState(ENeighborState::NS_HUNT);
		}
	}
	return true;
}

bool UBehHouseWork::OnCrash(AFlatActor* pActor)
{
	return true;
}

bool UBehHouseWork::OnLook(AFlatActor* pActor)
{
	if (m_pSosed->ProtoData.AutoRestore.Find(pActor) >= 0 && !pActor->GetHelperComponent()->TransformPossible(1))
	{
		if (m_MovedObjects.Find(pActor) < 0)
		{
			m_MovedObjects.Add(pActor);
		}
	}
	if (m_nState == 0)
	{
		m_pSosed->SetState(ENeighborState::NS_HUNT);
		InsertBehavior<UBehHunt>(NULL, NULL)->NotifyObjectMoved(pActor);
	}
	return true;
}

bool UBehHouseWork::OnEffect(ESosedEffect eEffect, AActor* pActor)
{
	if (eEffect != ESosedEffect::SF_Firework)
	{
		return eEffect == ESosedEffect::SF_LeftObject;
	}
	UBehStun* pStun = CreateBehavior<UBehStun>(this);
	pStun->m_fTime = Cast<AFirework>(pActor)->StunTime;
	m_nState = 5;
	return true;
}

void UBehHouseWork::OnMatineeEnd()
{
	if (m_nState != 6)
	{
		return;
	}
	TryRestore();
	m_pHuman->SetFear(true);
	UFlatStatics::HideMatinee(m_pSosed->ProtoData.MatineeCamera, false);
	Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->RestoreLevel();
}

AFlatActor* UBehHouseWork::FindTaskObject(UClass* Class)
{
	AFlatActor* Best = nullptr;
	float Distance = MAX_FLT;
	for (TActorIterator<AFlatActor> It(GetWorld(), Class); It; ++It)
	{
		AFlatActor* Object = *It;
		UFlatComponent* Flat = Object->GetFlatComponent();
		const float* RetryAt = m_FailedObjects.Find(Object);
		if (!IsValid(Object) || !Object->HasActorBegunPlay() || !Flat ||
			(RetryAt && *RetryAt > GetWorld()->GetTimeSeconds()) ||
			(Flat->Mode != EFlatMode::FM_Fixed && Flat->Mode != EFlatMode::FM_Free)) continue;
		const FVector Point = Flat->SosedPoints.Num() ? Flat->CalcTargetLocation(m_pSosed) : Object->GetActorLocation();
		const float CandidateDistance = (Point - m_pSosed->GetActorLocation()).SizeSquared();
		if (CandidateDistance < Distance && m_pSosed->CanReachTaskLocation(Point))
		{
			Best = Object; Distance = CandidateDistance;
		}
	}
	return Best;
}

int32 UBehHouseWork::SelectTask()
{
	for (int32 Attempt = 0; Attempt < 7; ++Attempt)
	{
		if (!m_TaskOrder.Num())
		{
			for (int32 Kind = 0; Kind < 7; ++Kind) m_TaskOrder.Add(Kind);
			for (int32 Index = 6; Index > 0; --Index) m_TaskOrder.Swap(Index, FMath::RandHelper(Index + 1));
			if (m_TaskOrder.Last() + 1 == m_nTask) m_TaskOrder.Swap(0, 6);
		}
		const int32 Kind = m_TaskOrder.Pop();
		AFlatActor* Object = nullptr;
		switch (Kind)
		{
		case 0: Object = FindTaskObject(ATV::StaticClass()); break;
		case 1: Object = FindTaskObject(ADrink::StaticClass()); break;
		case 2: Object = FindTaskObject(AToilet::StaticClass()); break;
		case 3: Object = FindTaskObject(ABath::StaticClass()); break;
		case 4:
			if (!m_pSosed->Animations.Training1 && !m_pSosed->Animations.Training2) continue;
			CreateBehavior<UBehJerks>(this);
			m_ActiveObject.Reset();
			return Kind + 1;
		case 5: Object = FindTaskObject(AWashStand::StaticClass()); break;
		case 6:
			Object = FindTaskObject(ABed::StaticClass());
			if (!Object) Object = FindTaskObject(AArmChair::StaticClass());
			break;
		}
		if (!Object) continue;
		m_ActiveObject = Object;
		switch (Kind)
		{
		case 0: CreateBehavior<UBehTV>(this)->m_pTV = Cast<ATV>(Object); break;
		case 1: CreateBehavior<UBehDrink>(this)->m_pDrink = Cast<ADrink>(Object); break;
		case 2: CreateBehavior<UBehToilet>(this)->m_pToilet = Cast<AToilet>(Object); break;
		case 3: CreateBehavior<UBehWashBody>(this)->m_pBath = Cast<ABath>(Object); break;
		case 5: CreateBehavior<UBehWashHands>(this)->m_pWashStand = Cast<AWashStand>(Object); break;
		case 6:
		{
			UBehSleep* Sleep = CreateBehavior<UBehSleep>(this);
			Sleep->m_pBed = Cast<ABed>(Object);
			Sleep->m_pArmChair = Cast<AArmChair>(Object);
			break;
		}
		}
		UE_LOG(LogTemp, Log, TEXT("Neighbor routine: kind=%d object=%s"), Kind + 1, *Object->GetName());
		return Kind + 1;
	}
	CreateBehavior<UBehWait>(this)->m_fTime = 1.0f;
	return 0;
}

void UBehHouseWork::TryRestore()
{
	m_pSosed->SetSpeed(ESpeedCharacter::STEALUP);
	while (m_HeardObjects.Num() > 0)
	{
		if ((m_HeardObjects.Last()->GetFlatComponent()->Mode == EFlatMode::FM_Fixed || m_HeardObjects.Last()->GetFlatComponent()->Mode == EFlatMode::FM_Free) && !m_HeardObjects.Last()->GetClass()->IsChildOf(AWindow::StaticClass()))
		{
			break;
		}
		m_HeardObjects.RemoveAt(m_HeardObjects.Num() - 1);
	}
	while (m_MovedObjects.Num() > 0)
	{
		if ((m_MovedObjects.Last()->GetFlatComponent()->Mode == EFlatMode::FM_Fixed || m_MovedObjects.Last()->GetFlatComponent()->Mode == EFlatMode::FM_Free) && !m_MovedObjects.Last()->GetClass()->IsChildOf(AWindow::StaticClass()))
		{
			break;
		}
		m_MovedObjects.RemoveAt(m_MovedObjects.Num() - 1);
	}
	if (m_HeardObjects.Num() > 0)
	{
		m_pObject = m_HeardObjects.Last();
		m_nState = 3;
	}
	else if (m_MovedObjects.Num() > 0)
	{
		m_pObject = m_MovedObjects.Last();
		m_nState = 3;
	}
	else
	{
		m_nTrap = -1;
		m_nState = 0;
		return;
	}
	if (m_pObject->GetClass()->IsChildOf(AHandset::StaticClass()))
	{
		CreateBehavior<UBehPhone>(this)->m_pHandset = Cast<AHandset>(m_pObject);
		return;
	}
	CreateBehavior<UBehRestore>(this)->m_pObject = m_pObject;
}
