#include "HelloNeighborReborn.h"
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
	: m_pCurrentTask(NULL)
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
	Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->SetAutoRestore(true);
	m_pHuman->SetFear(true);
	m_pHuman->SetActorHiddenInGame(false);
	m_pSosed->OnSeeHuman.Remove(m_hSeeHuman);
	if (m_pSosed->ProtoData.HurlOut)
	{
		m_pSosed->ProtoData.HurlOut->OnStop.RemoveDynamic(this, &UBehHouseWork::OnMatineeEnd);
	}
}

// The running data's volume entered by the player: UBehRunning. The player caught: the hurl out matinee.
void UBehHouseWork::OnTick(float DeltaTime)
{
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

// The child done (its code does not matter):
//   0, 7 the scan task out; the next scan task, else the next house task
//   1 looked at the player: still yellow or red: attacking; else his place checked at walking speed (2)
//   2 his place checked: done, hunting
//   5 out of the stun: the next object to put back
void UBehHouseWork::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 0:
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

// The scan tasks changed: something to do at once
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

// Red: attacking. At the house tasks or a scan task: green: his place checked at walking speed (2); yellow: turned to
// him, a look for the head's concentrate time (1).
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

// A sound heard (awake, or a dangerous one). An object heard before: ignored. Not seeing the player: hunting (the
// sound handed to the hunt); made by no one: he swears (2); else the object kept to put back, the phone answered.
// Seeing the player: done, hunting.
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

// An object of the auto restore list not in its place (placement slot 1): kept to put back. At the house tasks:
// hunting (the object handed to the hunt).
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

// A firework: stunned for its stun time (5). The other effects are handled (an object the player left) or not.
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

// The hurl out matinee over (6): the next object to put back, the fear back, the view back to the player where he is,
// the level restored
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

// The kinds (the type + 1 is returned): 0 a TV, 1 a drink, 2 the toilet, 3 a bath, 4 the gymnastics, 5 a wash stand,
// 6 a bed, else an armchair; 7 none. An object of the kind not used by the idle tasks yet (AFlatActor::m_nIdleUsed) is
// taken and marked used; all of them used: all free again, and another kind is tried.
int32 UBehHouseWork::SelectTask()
{
	for (int32 i = 0; i < 100; i++)
	{
		int32 nTask;
		do
		{
			nTask = FMath::RandHelper(8);
		}
		while (nTask + 1 == m_nTask);
		switch (nTask)
		{
		case 0:
			for (TGameObjectIterator<ATV> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehTV>(this)->m_pTV = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<ATV> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			break;
		case 1:
			for (TGameObjectIterator<ADrink> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehDrink>(this)->m_pDrink = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<ADrink> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			break;
		case 2:
			for (TGameObjectIterator<AToilet> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehToilet>(this)->m_pToilet = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<AToilet> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			break;
		case 3:
			for (TGameObjectIterator<ABath> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehWashBody>(this)->m_pBath = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<ABath> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			break;
		case 4:
			CreateBehavior<UBehJerks>(this);
			return nTask + 1;
		case 5:
			for (TGameObjectIterator<AWashStand> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehWashHands>(this)->m_pWashStand = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<AWashStand> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			break;
		case 6:
			for (TGameObjectIterator<ABed> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehSleep>(this)->m_pBed = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<ABed> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			for (TGameObjectIterator<AArmChair> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay() && It->m_nIdleUsed == 0)
				{
					CreateBehavior<UBehSleep>(this)->m_pArmChair = *It;
					It->SetIdleUsed(1);
					return nTask + 1;
				}
			}
			for (TGameObjectIterator<AArmChair> It; It; ++It)
			{
				It->SetIdleUsed(0);
			}
			break;
		}
	}
	return 0;
}

// The ends of the lists: the objects that cannot be put back (in a hand, deleted, suspended) and the windows dropped,
// down to an object that can. The last one heard, else the last one moved: put back (3; the phone: answered). None:
// the house tasks (0).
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
