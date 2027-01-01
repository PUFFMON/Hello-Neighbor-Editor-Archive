// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehAnimPoint.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/NeighborAnimPoint.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehAnimPoint::UBehAnimPoint()
{
	m_pNeighborAnimPoint = nullptr;
	m_nCurAnimation = 0;
	SetDebugName(TEXT("BehAnimPoint"));
}

void UBehAnimPoint::Initialize(ANeighborAnimPoint* pNeighborAnimPoint)
{
	m_pNeighborAnimPoint = pNeighborAnimPoint;
}

void UBehAnimPoint::OnStart()
{
	Super::OnStart();
	if (m_pNeighborAnimPoint)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pNeighborAnimPoint, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehAnimPoint::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	const TArray<FAnimPointParams>* pAnimations = m_pNeighborAnimPoint ? &m_pNeighborAnimPoint->GetAnimations() : nullptr;
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE:
		if (eExitCode == EBehaviorExitCode::CODE_OK && pAnimations->IsValidIndex(m_nCurAnimation))
		{
			m_pSosed->SetActorRotation(m_pNeighborAnimPoint->GetActorRotation());
			const FAnimPointParams& Param = (*pAnimations)[m_nCurAnimation];
			CreateBehavior<UBehAnim>(this)->FastInit(Param.Animation, Param.CycleCounter, Param.ResetPose);
			if (Param.Sound)
			{
				m_pSosed->PlaySound(Param.Sound);
			}
			++m_nCurAnimation;
			SetState(EBehaviorState::BS_LOOP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_LOOP:
		m_pSosed->StopSound((*pAnimations)[m_nCurAnimation - 1].Sound);
		if (m_nCurAnimation < pAnimations->Num() && (*pAnimations)[m_nCurAnimation].Animation)
		{
			const FAnimPointParams& Param = (*pAnimations)[m_nCurAnimation];
			CreateBehavior<UBehAnim>(this)->FastInit(Param.Animation, Param.CycleCounter, Param.ResetPose);
			if (Param.Sound)
			{
				m_pSosed->PlaySound(Param.Sound);
			}
			++m_nCurAnimation;
			SetState(EBehaviorState::BS_LOOP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			SetState(EBehaviorState::BS_END);
		}
		break;
	case EBehaviorState::BS_END:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	default:
		break;
	}
}

void UBehAnimPoint::OnDestroy()
{
	m_pSosed->ResetAnims();
	if (m_nCurAnimation > 0 && m_pNeighborAnimPoint->GetAnimations().IsValidIndex(m_nCurAnimation - 1))
	{
		m_pSosed->StopSound(m_pNeighborAnimPoint->GetAnimations()[m_nCurAnimation - 1].Sound);
	}
}
