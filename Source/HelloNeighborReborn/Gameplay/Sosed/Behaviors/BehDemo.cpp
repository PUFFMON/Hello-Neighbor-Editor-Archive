// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehDemo.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Toilet.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/ArmChair.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehTV.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehDrink.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehToilet.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashBody.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehJerks.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashHands.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehSleep.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"

UBehDemo::UBehDemo()
{
	m_nCurTask = 0;
	m_bNeedAttack = false;
	SetDebugName(TEXT("BehDemo"));
	SetClassType(EBehaviorClassType::BEH_DEMO);
}

void UBehDemo::Initialize(const TArray<FDemoTask>& Tasks)
{
	m_Tasks = Tasks;
}

void UBehDemo::NeedAttack(bool bAttack)
{
	m_bNeedAttack = bAttack;
}

void UBehDemo::OnStart()
{
	Super::OnStart();
	m_pSosed->SetSpeed(m_pSosed->m_eIdleSpeed);
	m_HandleDelegate = m_pSosed->OnVisibleHuman.AddUObject(this, &UBehDemo::OnVisibleHuman);
	if (!NextTask())
	{
		Finish(EBehaviorExitCode::CODE_OK);
		m_pSosed->SetState(ENeighborState::NS_IDLE);
	}
}

void UBehDemo::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	++m_nCurTask;
	if (!NextTask())
	{
		Finish(EBehaviorExitCode::CODE_OK);
		m_pSosed->SetState(ENeighborState::NS_IDLE);
	}
}

bool UBehDemo::NextTask()
{
	if (m_nCurTask >= m_Tasks.Num())
	{
		return false;
	}
	FDemoTask& Task = m_Tasks[m_nCurTask];
	float* pTime = Task.m_fTimeTask > 0.0f ? &Task.m_fTimeTask : nullptr;
	if (!Task.m_pActor)
	{
		if (Task.m_eType == ETypeTask::WAIT)
		{
			CreateBehavior<UBehWait>(this)->Initialize(Task.m_fTimeTask);
			return true;
		}
		if (Task.m_eType == ETypeTask::LOOKAROUND)
		{
			CreateBehavior<UBehLookAround>(this);
			return true;
		}
		return false;
	}
	switch (Task.m_eType)
	{
	case ETypeTask::TV:
		CreateBehavior<UBehTV>(this)->Initialize(Cast<ATV>(Task.m_pActor), pTime);
		break;
	case ETypeTask::DRINK:
		CreateBehavior<UBehDrink>(this)->Initialize(Cast<ADrink>(Task.m_pActor), pTime);
		break;
	case ETypeTask::TOILET:
		CreateBehavior<UBehToilet>(this)->Initialize(Cast<AToilet>(Task.m_pActor), pTime);
		break;
	case ETypeTask::BATH:
		CreateBehavior<UBehWashBody>(this)->Initialize(Cast<ABath>(Task.m_pActor), pTime);
		break;
	case ETypeTask::GYMNASTICS:
	{
		UBehJerks* pBeh = CreateBehavior<UBehJerks>(this);
		if (pTime)
		{
			pBeh->Initialize(*pTime);
		}
		break;
	}
	case ETypeTask::WASHHANDS:
		CreateBehavior<UBehWashHands>(this)->Initialize(Cast<AWashStand>(Task.m_pActor), pTime);
		break;
	case ETypeTask::SLEEP:
	{
		UBehSleep* pBeh = CreateBehavior<UBehSleep>(this);
		if (ABed* pBed = Cast<ABed>(Task.m_pActor))
		{
			pBeh->Initialize(pBed, pTime);
		}
		else if (AArmChair* pArmChair = Cast<AArmChair>(Task.m_pActor))
		{
			pBeh->Initialize(pArmChair, pTime);
		}
		break;
	}
	case ETypeTask::MOVE:
		CreateBehavior<UBehMove>(this)->FastInit2(Task.m_pActor, 360.0f);
		break;
	case ETypeTask::LOOKAROUND:
		CreateBehavior<UBehLookAround>(this);
		break;
	default:
		break;
	}
	return true;
}

void UBehDemo::OnVisibleHuman(AHuman* pHuman)
{
	if (m_bNeedAttack && m_pSosed->GetState() != ENeighborState::NS_ATTACK)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
	}
}

void UBehDemo::OnDestroy()
{
	m_pSosed->ResetAnims();
	m_pSosed->OnVisibleHuman.Remove(m_HandleDelegate);
}
