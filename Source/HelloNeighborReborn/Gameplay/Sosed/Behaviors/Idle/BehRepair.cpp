// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehRepair.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehRepair::UBehRepair()
{
	m_pTV = nullptr;
	SetDebugName(TEXT("BehRepair"));
}

void UBehRepair::Initialize(ATV* pTV)
{
	m_pTV = pTV;
}

void UBehRepair::OnStart()
{
	Super::OnStart();
	if (m_pTV)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pTV, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

bool UBehRepair::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (m_pTV && pAnimation == m_pTV->AnimOnOff)
	{
		m_pTV->SetTumblerState(ETumblerState::TUMBLER_OFF);
		return true;
	}
	return false;
}

void UBehRepair::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_END)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else if (m_eState == EBehaviorState::BS_MOVE)
	{
		if (eExitCode != EBehaviorExitCode::CODE_OK)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		if (m_pTV)
		{
			m_pSosed->RotationToPoint(m_pTV->GetActorLocation());
			if (FVector::Dist(m_pTV->GetActorLocation(), m_pTV->GetStartTransform().GetLocation()) < 10.0f && m_pTV->GetTumblerState() == ETumblerState::TUMBLER_ON)
			{
				CreateBehavior<UBehAnim>(this)->FastInit(m_pTV->AnimOnOff, 1, true);
				SetState(EBehaviorState::BS_END);
				return;
			}
		}
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

void UBehRepair::OnDestroy()
{
	m_pSosed->ResetAnims();
}
