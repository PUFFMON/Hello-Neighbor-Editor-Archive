#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehDemo.h"
#include "Gameplay/Objects/ArmChair.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Objects/Toilet.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Sosed/Behaviors/BehDrink.h"
#include "Gameplay/Sosed/Behaviors/BehJerks.h"
#include "Gameplay/Sosed/Behaviors/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/BehSleep.h"
#include "Gameplay/Sosed/Behaviors/BehToilet.h"
#include "Gameplay/Sosed/Behaviors/BehTV.h"
#include "Gameplay/Sosed/Behaviors/BehWashBody.h"
#include "Gameplay/Sosed/Behaviors/BehWashHands.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"

UBehDemo::UBehDemo()
	: m_nTask(0)
	, m_bAttack(false)
{
	m_strName = TEXT("BehDemo");
	m_eClassType = BEH_DEMO;
}

void UBehDemo::InitTasks(const TArray<FDemoTask>& Tasks)
{
	m_Tasks = Tasks;
}

static const float* GetTime(const FDemoTask& Task)
{
	return Task.m_fTimeTask > 0.0f ? &Task.m_fTimeTask : NULL;
}

bool UBehDemo::NextTask()
{
	if (m_nTask >= m_Tasks.Num())
	{
		return false;
	}
	FDemoTask& Task = m_Tasks[m_nTask];
	if (!Task.m_pActor)
	{
		if (Task.m_eType == ETypeTask::WAIT)
		{
			CreateBehavior<UBehWait>(this)->m_fTime = Task.m_fTimeTask;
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
	case ETypeTask::MOVE:
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_vLocation = Task.m_pActor->GetActorLocation();
		pMove->m_fYaw = 360.0f;
		break;
	}
	case ETypeTask::LOOKAROUND:
		CreateBehavior<UBehLookAround>(this);
		break;
	case ETypeTask::TV:
	{
		ATV* pActor = Cast<ATV>(Task.m_pActor);
		checkf(pActor, TEXT("Object not class ATV"));
		UBehTV* pBehavior = CreateBehavior<UBehTV>(this);
		const float* pTime = GetTime(Task);
		pBehavior->m_pTV = pActor;
		if (pTime) pBehavior->m_fTime = *pTime;
		break;
	}
	case ETypeTask::DRINK:
	{
		ADrink* pActor = Cast<ADrink>(Task.m_pActor);
		checkf(pActor, TEXT("Object not class ADrink"));
		UBehDrink* pBehavior = CreateBehavior<UBehDrink>(this);
		const float* pTime = GetTime(Task);
		pBehavior->m_pDrink = pActor;
		if (pTime) pBehavior->m_fTime = *pTime;
		break;
	}
	case ETypeTask::TOILET:
	{
		AToilet* pActor = Cast<AToilet>(Task.m_pActor);
		checkf(pActor, TEXT("Object not class AToilet"));
		UBehToilet* pBehavior = CreateBehavior<UBehToilet>(this);
		const float* pTime = GetTime(Task);
		pBehavior->m_pToilet = pActor;
		if (pTime) pBehavior->m_fTime = *pTime;
		break;
	}
	case ETypeTask::BATH:
	{
		ABath* pActor = Cast<ABath>(Task.m_pActor);
		checkf(pActor, TEXT("Object not class ABath"));
		UBehWashBody* pBehavior = CreateBehavior<UBehWashBody>(this);
		const float* pTime = GetTime(Task);
		pBehavior->m_pBath = pActor;
		if (pTime) pBehavior->m_fTime = *pTime;
		break;
	}
	case ETypeTask::GYMNASTICS:
	{
		UBehJerks* pBehavior = CreateBehavior<UBehJerks>(this);
		const float* pTime = GetTime(Task);
		if (pTime) pBehavior->m_fTime = *pTime;
		break;
	}
	case ETypeTask::WASHHANDS:
	{
		AWashStand* pActor = Cast<AWashStand>(Task.m_pActor);
		checkf(pActor, TEXT("Object not class AWashStand"));
		UBehWashHands* pBehavior = CreateBehavior<UBehWashHands>(this);
		const float* pTime = GetTime(Task);
		pBehavior->m_pWashStand = pActor;
		if (pTime) pBehavior->m_fTime = *pTime;
		break;
	}
	case ETypeTask::SLEEP:
		UBehSleep* pBehavior = CreateBehavior<UBehSleep>(this);
		if (ABed* pBed = Cast<ABed>(Task.m_pActor))
		{
			const float* pTime = GetTime(Task);
			pBehavior->m_pBed = pBed;
			if (pTime) pBehavior->m_fTime = *pTime;
			break;
		}
		AArmChair* pActor = Cast<AArmChair>(Task.m_pActor);
		checkf(pActor, TEXT("Object not class ABed or AArmChair"));
		if (pActor)
		{
			const float* pTime = GetTime(Task);
			pBehavior->m_pArmChair = pActor;
			if (pTime) pBehavior->m_fTime = *pTime;
		}
		break;
	}
	return true;
}

void UBehDemo::OnStart()
{
	m_pSosed->SetSpeed(m_pSosed->m_eIdleSpeed);
	m_hSeeHuman = m_pSosed->OnSeeHuman.AddUObject(this, &UBehDemo::OnVisibleHuman);
	if (!NextTask())
	{
		m_eExitCode = SUCCESS_CODE;
		m_pSosed->SetState(ENeighborState::NS_IDLE);
	}
}

void UBehDemo::OnDestroy()
{
	m_pSosed->ResetAnimation();
	m_pSosed->OnSeeHuman.Remove(m_hSeeHuman);
}

void UBehDemo::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	m_nTask++;
	if (!NextTask())
	{
		m_eExitCode = SUCCESS_CODE;
		m_pSosed->SetState(ENeighborState::NS_IDLE);
	}
}

void UBehDemo::OnVisibleHuman(AHuman* pHuman)
{
	if (m_bAttack && m_pSosed->m_eState != ENeighborState::NS_ATTACK)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
	}
}
