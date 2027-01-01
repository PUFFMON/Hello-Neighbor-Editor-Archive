// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehDrink.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Sosed/Behaviors/Base/BehTake.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehSleep.h"
#include "Gameplay/Sosed/Behaviors/Base/BehRestore.h"

UBehDrink::UBehDrink()
{
	m_pDrink = nullptr;
	m_fTime = 7.0f;
	SetDebugName(TEXT("BehDrink"));
}

UBehDrink* UBehDrink::FastInit(ADrink* _pDrink, AFlatActor* _pRestObject, float _restTime)
{
	restTime = _restTime;
	m_pDrink = _pDrink;
	pRestObject = _pRestObject;
	return this;
}

void UBehDrink::Initialize(ADrink* pDrink, float* pTime)
{
	m_pDrink = pDrink;
	if (pTime)
	{
		m_fTime = *pTime;
	}
}

void UBehDrink::OnStart()
{
	Super::OnStart();
	if (m_pDrink)
	{
		CreateBehavior<UBehTake>(this)->FastInit(m_pDrink, ESosedSocket::SS_Hand);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehDrink::OnTick(float deltaTime)
{
	m_fTime -= deltaTime;
}

void UBehDrink::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pDrink->m_pAnimStartDrink, 1, false);
			SetState(EBehaviorState::BS_LOOP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_LOOP:
	{
		UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
		if (m_fTime > 0.0f)
		{
			pBeh->FastInit(m_pDrink->m_pAnimLoopDrink, 1, false);
			pBeh->UpdateLaunchedBehavior();
			m_pSosed->PlaySound(m_pSosed->Sounds.Drink);
		}
		else
		{
			pBeh->FastInit(m_pDrink->m_pAnimEndDrink, 1, false);
			m_pSosed->StopSound(m_pSosed->Sounds.Drink);
			SetState(EBehaviorState::BS_END);
		}
		break;
	}
	case EBehaviorState::BS_END:
		m_pSosed->ResetAnims();
		CreateBehavior<UBehRestore>(this)->FastInit(m_pDrink);
		SetState(EBehaviorState::BS_RETURN);
		break;
	case EBehaviorState::BS_RETURN:
		if (m_pDrink->GetHypnotic())
		{
			CreateBehavior<UBehSleep>(this);
			SetState(EBehaviorState::BS_SLEEP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
		break;
	case EBehaviorState::BS_SLEEP:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	default:
		break;
	}
}

void UBehDrink::OnDestroy()
{
	m_pSosed->ResetAnims();
	m_pSosed->StopSound(m_pSosed->Sounds.Drink);
}
