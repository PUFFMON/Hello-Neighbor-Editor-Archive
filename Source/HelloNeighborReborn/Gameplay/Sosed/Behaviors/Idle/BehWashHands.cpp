// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashHands.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehWashHands::UBehWashHands()
{
	m_pWashStand = nullptr;
	m_fTime = 10.0f;
	SetDebugName(TEXT("BehWashHands"));
}

void UBehWashHands::Initialize(AWashStand* pWashStand, float* pTime)
{
	m_pWashStand = pWashStand;
	if (pTime)
	{
		m_fTime = *pTime;
	}
}

void UBehWashHands::OnStart()
{
	Super::OnStart();
	if (m_pWashStand)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pWashStand, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehWashHands::OnTick(float deltaTime)
{
	m_fTime -= deltaTime;
}

bool UBehWashHands::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation == m_pWashStand->AnimWashStart || pAnimation == m_pWashStand->AnimWashEnd)
	{
		m_pWashStand->EventAnimNotify(pAnimNotify, pAnimation);
		return true;
	}
	return false;
}

void UBehWashHands::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_MOVE)
	{
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->RotationToPoint(m_pWashStand->GetActorLocation());
			CreateBehavior<UBehAnim>(this)->FastInit(m_pWashStand->AnimWashStart, 1, false);
			SetState(EBehaviorState::BS_LOOP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
	}
	else if (m_eState == EBehaviorState::BS_LOOP)
	{
		UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
		if (m_fTime > 0.0f)
		{
			pBeh->FastInit(m_pWashStand->AnimWashLoop, 1, false);
			pBeh->UpdateLaunchedBehavior();
		}
		else
		{
			pBeh->FastInit(m_pWashStand->AnimWashEnd, 1, false);
			SetState(EBehaviorState::BS_END);
		}
	}
	else if (m_eState == EBehaviorState::BS_END)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

void UBehWashHands::OnDestroy()
{
	m_pSosed->ResetAnims();
}
