// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehHouseWork.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Toilet.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/ArmChair.h"
#include "Gameplay/Objects/NeighborAnimPoint.h"
#include "Gameplay/Objects/Firework.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehTV.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehDrink.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehToilet.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashBody.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashHands.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehSleep.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehAnimPoint.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehJerks.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheck.h"
#include "Gameplay/Sosed/Behaviors/Base/BehStun.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehPhone.h"
#include "Gameplay/Sosed/Behaviors/Base/BehRestore.h"

namespace
{
	/** First object of a class that was not used yet. When all were used the marks are cleared for the next try. */
	template<class T>
	T* SelectIdleObject()
	{
		for (TObjectIterator<T> it; it; ++it)
		{
			if (it->IsActorInitialized() && it->HasActorBegunPlay() && it->GetIdleSelect() == 0)
			{
				return *it;
			}
		}
		for (TObjectIterator<T> it; it; ++it)
		{
			it->SetIdleSelect(0);
		}
		return nullptr;
	}

	/** Drops objects from the end of the list that are neither standing in place nor free to take. */
	void RemoveUsedObjects(TArray<AFlatActor*>& Objects)
	{
		while (Objects.Num() > 0)
		{
			AFlatActor* pObject = Objects.Last();
			const EFlatMode Mode = pObject->GetFlatComponent()->Mode;
			if ((Mode == EFlatMode::FM_Fixed || Mode == EFlatMode::FM_Free) && !pObject->IsA<AWindow>())
			{
				break;
			}
			Objects.RemoveAt(Objects.Num() - 1);
		}
	}
}

UBehHouseWork::UBehHouseWork()
{
	m_pCurrentTask = nullptr;
	m_srDebugName = TEXT("BehHouseWork");
	m_eClassType = EBehaviorClassType::BEH_HOUSEWORK;
}

void UBehHouseWork::OnStart()
{
	DelegateHandle = m_pSosed->OnVisibleHuman.AddUObject(this, &UBehHouseWork::OnVisibleHuman);
	m_pSosed->SetSpeed(m_pSosed->m_eIdleSpeed);
	m_pCurrentTask = m_pSosed->CreateTask(this, nullptr);
	if (m_pCurrentTask)
	{
		state = BS_EXECUTE_TASK;
	}
	else
	{
		action = SelectRandomObject();
		state = ES_ACTION;
	}
}

void UBehHouseWork::OnTick(float DeltaTime)
{
}

void UBehHouseWork::OnMatineeEnd()
{
}

bool UBehHouseWork::CheckHumanVisible()
{
	const EVisibleLevel visibleLevel = m_pSosed->GetVisibleLevel();
	if (visibleLevel == EVisibleLevel::VL_Green)
	{
		m_pSosed->SetSpeed(ESpeedCharacter::WALK);
		CreateBehavior<UBehCheck>(this)->FastInit(m_pHuman->GetActorLocation());
		state = ES_CHECK;
		return false;
	}
	if (visibleLevel == EVisibleLevel::VL_Yellow)
	{
		m_pSosed->SetActorRotationYaw((m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).Rotation().Yaw);
		CreateBehavior<UBehWait>(this)->Initialize(m_pSosed->Head.ConcentrateTime);
		state = ES_CONCENTRATE;
		return false;
	}
	if (visibleLevel == EVisibleLevel::VL_Red)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
		return false;
	}
	return true;
}

void UBehHouseWork::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (state)
	{
	case ES_ACTION:
	case BS_EXECUTE_TASK:
		if (m_pCurrentTask)
		{
			m_pSosed->RemoveTask(m_pCurrentTask);
			m_pCurrentTask = m_pSosed->GeNearTask(this, 400.0f);
		}
		if (!m_pCurrentTask)
		{
			m_pCurrentTask = m_pSosed->CreateTask(this, nullptr);
		}
		if (m_pCurrentTask)
		{
			state = BS_EXECUTE_TASK;
		}
		else
		{
			action = SelectRandomObject();
			state = ES_ACTION;
		}
		break;
	case ES_CONCENTRATE:
		if (m_pSosed->GetVisibleLevel() >= EVisibleLevel::VL_Yellow)
		{
			m_pSosed->SetState(ENeighborState::NS_ATTACK);
		}
		else
		{
			m_pSosed->SetSpeed(ESpeedCharacter::WALK);
			CreateBehavior<UBehCheck>(this)->FastInit(m_pHuman->GetActorLocation());
			state = ES_CHECK;
		}
		break;
	case ES_CHECK:
		Finish(EBehaviorExitCode::CODE_OK);
		m_pSosed->SetState(ENeighborState::NS_HUNT);
		break;
	case ES_EFFECT:
		TryAction();
		break;
	default:
		break;
	}
}

UBehHouseWork::EAction UBehHouseWork::SelectRandomObject()
{
	for (int32 i = 0; i < 100; ++i)
	{
		EAction eNewAction;
		do
		{
			eNewAction = (EAction)FMath::RandRange(EA_UNKNOWN + 1, EA_MAX - 1);
		}
		while (eNewAction == action);

		switch (eNewAction)
		{
		case EA_TV:
			if (ATV* pActor = SelectIdleObject<ATV>())
			{
				CreateBehavior<UBehTV>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			break;
		case EA_DRINK:
			if (ADrink* pActor = SelectIdleObject<ADrink>())
			{
				CreateBehavior<UBehDrink>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			break;
		case EA_TOILET:
			if (AToilet* pActor = SelectIdleObject<AToilet>())
			{
				CreateBehavior<UBehToilet>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			break;
		case EA_BATH:
			if (ABath* pActor = SelectIdleObject<ABath>())
			{
				CreateBehavior<UBehWashBody>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			break;
		case EA_GYMNASTICS:
			CreateBehavior<UBehJerks>(this);
			return eNewAction;
		case EA_WASHHANDS:
			if (AWashStand* pActor = SelectIdleObject<AWashStand>())
			{
				CreateBehavior<UBehWashHands>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			break;
		case EA_SLEEP:
			if (ABed* pActor = SelectIdleObject<ABed>())
			{
				CreateBehavior<UBehSleep>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			if (AArmChair* pActor = SelectIdleObject<AArmChair>())
			{
				CreateBehavior<UBehSleep>(this)->Initialize(pActor, nullptr);
				pActor->SetIdleSelect(1);
				return eNewAction;
			}
			break;
		case EA_ANIMPOINT:
		{
			TArray<ANeighborAnimPoint*> Arr;
			for (TObjectIterator<ANeighborAnimPoint> it; it; ++it)
			{
				ANeighborAnimPoint* pActor = *it;
				if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && pActor->GetAnimations().Num() > 0 && pActor->GetAnimations()[0].Animation)
				{
					Arr.Add(pActor);
				}
			}
			if (Arr.Num() > 0)
			{
				CreateBehavior<UBehAnimPoint>(this)->Initialize(Arr[FMath::RandRange(0, Arr.Num() - 1)]);
				return eNewAction;
			}
			break;
		}
		default:
			break;
		}
	}
	return EA_UNKNOWN;
}

void UBehHouseWork::OnVisibleHuman(AHuman* pHuman)
{
	const EVisibleLevel visibleLevel = m_pSosed->GetVisibleLevel();
	if (visibleLevel == EVisibleLevel::VL_Red)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
		return;
	}
	if (state == ES_ACTION || state == BS_EXECUTE_TASK)
	{
		if (visibleLevel == EVisibleLevel::VL_Green)
		{
			m_pSosed->SetSpeed(ESpeedCharacter::WALK);
			CreateBehavior<UBehCheck>(this)->FastInit(m_pHuman->GetActorLocation());
			state = ES_CHECK;
		}
		else if (visibleLevel == EVisibleLevel::VL_Yellow)
		{
			m_pSosed->SetActorRotationYaw((m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).Rotation().Yaw);
			CreateBehavior<UBehWait>(this)->Initialize(m_pSosed->Head.ConcentrateTime);
			state = ES_CONCENTRATE;
		}
	}
}

void UBehHouseWork::TryAction()
{
	m_pSosed->SetSpeed(ESpeedCharacter::STEALUP);
	RemoveUsedObjects(curStimulus);
	RemoveUsedObjects(curRestores);
	if (curStimulus.Num() > 0 || curRestores.Num() > 0)
	{
		pCurRestore = curStimulus.Num() > 0 ? curStimulus.Last() : curRestores.Last();
		state = ES_RESTORE;
		if (AHandset* pHandset = Cast<AHandset>(pCurRestore))
		{
			CreateBehavior<UBehPhone>(this)->FastInit(pHandset);
		}
		else
		{
			CreateBehavior<UBehRestore>(this)->FastInit(pCurRestore);
		}
	}
	else
	{
		totalId = -1;
		state = ES_ACTION;
	}
}

bool UBehHouseWork::OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource)
{
	if (!m_pSosed->IsEyesOpened() && sound.Category != ESoundCategory::FSC_Danger)
	{
		return true;
	}
	if (!(pSource && curStimulus.Find(pSource) >= 0) && m_pSosed->CalcHumanTargetVisible() >= EVisibleLevel::VL_Green)
	{
		Finish(EBehaviorExitCode::CODE_OK);
		m_pSosed->SetState(ENeighborState::NS_HUNT);
		return true;
	}
	if (pSource && curStimulus.Find(pSource) >= 0)
	{
		return true;
	}
	m_pSosed->SetState(ENeighborState::NS_HUNT);
	InsertBehavior<UBehHunt>(nullptr, nullptr)->NotifyListen(sound, location, pSource);
	if (pSource)
	{
		curStimulus.Add(pSource);
		if (pSource->IsA<AHandset>())
		{
			TryAction();
		}
	}
	else
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
		state = ES_CHECK;
	}
	return true;
}

bool UBehHouseWork::OnLook(AFlatActor* pObject)
{
	if (state == ES_ACTION)
	{
		m_pSosed->SetState(ENeighborState::NS_HUNT);
		InsertBehavior<UBehHunt>(nullptr, nullptr)->NotifyLook(pObject);
	}
	return true;
}

bool UBehHouseWork::OnEffect(ESosedEffect effect, AFlatActor* pSource)
{
	if (effect == ESosedEffect::SF_Firework)
	{
		CreateBehavior<UBehStun>(this)->FastInit(Cast<AFirework>(pSource)->StunTime);
		state = ES_EFFECT;
		return true;
	}
	return effect == ESosedEffect::SF_LeftObject;
}

bool UBehHouseWork::OnCollide(AFlatActor* pObject)
{
	m_pSosed->SetState(ENeighborState::NS_ATTACK);
	return true;
}

bool UBehHouseWork::OnAddNewTask(bool bNeedRunTask)
{
	if (bNeedRunTask)
	{
		m_pCurrentTask = m_pSosed->CreateTask(this, nullptr);
		if (m_pCurrentTask)
		{
			state = BS_EXECUTE_TASK;
		}
	}
	return true;
}

EBehaviorMode UBehHouseWork::GetSelfMode()
{
	return EBehaviorMode::BM_Idle;
}

void UBehHouseWork::OnDestroy()
{
	if (m_pHuman)
	{
		m_pHuman->m_FearParams.m_bEnable = true;
		m_pHuman->SetActorHiddenInGame(false);
	}
	if (m_pSosed)
	{
		m_pSosed->OnVisibleHuman.Remove(DelegateHandle);
	}
}
