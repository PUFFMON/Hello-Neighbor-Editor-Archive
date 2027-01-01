// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehToilet.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Toilet.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashHands.h"

UBehToilet::UBehToilet()
{
	m_pToilet = nullptr;
	m_fTime = 10.0f;
	SetDebugName(TEXT("BehToilet"));
}

void UBehToilet::Initialize(AToilet* pToilet, float* pTime)
{
	m_pToilet = pToilet;
	if (pTime)
	{
		m_fTime = *pTime;
	}
}

void UBehToilet::OnStart()
{
	Super::OnStart();
	if (m_pToilet)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pToilet, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehToilet::OnTick(float deltaTime)
{
	m_fTime -= deltaTime;
}

void UBehToilet::OnRelease(EBehaviorExitCode eExitCode)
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
			m_pSosed->RotationToPoint(m_pToilet->GetActorLocation());
			CreateBehavior<UBehAnim>(this)->FastInit(m_pToilet->AnimToiletStart, 1, false);
			SetState(EBehaviorState::BS_LOOP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_LOOP:
		if (m_fTime > 0.0f)
		{
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			pBeh->FastInit(m_pToilet->AnimToiletLoop, 1, false);
			pBeh->UpdateLaunchedBehavior();
			m_pSosed->PlaySound(m_pSosed->Sounds.Toilet);
		}
		else
		{
			m_pSosed->StopSound(m_pSosed->Sounds.Toilet);
			CreateBehavior<UBehAnim>(this)->FastInit(m_pToilet->AnimToiletEnd, 1, true);
			SetState(EBehaviorState::BS_ACTION);
		}
		break;
	case EBehaviorState::BS_ACTION:
	{
		AWashStand* pWashStand = nullptr;
		for (TObjectIterator<AWashStand> it; it && !pWashStand; ++it)
		{
			if (it->IsActorInitialized() && it->HasActorBegunPlay() && FVector::Dist(it->GetActorLocation(), m_pSosed->GetActorLocation()) < 1000.0f)
			{
				pWashStand = *it;
			}
		}
		if (pWashStand)
		{
			CreateBehavior<UBehWashHands>(this)->Initialize(pWashStand, nullptr);
			SetState(EBehaviorState::BS_END);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
		break;
	}
	case EBehaviorState::BS_END:
		Finish(eExitCode);
		break;
	default:
		break;
	}
}

void UBehToilet::OnDestroy()
{
	m_pSosed->ResetAnims();
	m_pSosed->StopSound(m_pSosed->Sounds.Toilet);
}
