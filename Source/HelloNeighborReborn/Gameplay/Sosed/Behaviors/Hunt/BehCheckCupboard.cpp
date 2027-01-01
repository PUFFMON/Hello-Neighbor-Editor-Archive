// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckCupboard.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehCheckCupboard::UBehCheckCupboard()
{
	m_pCupboard = nullptr;
	SetDebugName(TEXT("BehCheckCupboard"));
	SetClassType(EBehaviorClassType::BEH_CHECK_CUPBOARD);
}

void UBehCheckCupboard::Initialize(ACupboard* pCupboard)
{
	m_pCupboard = pCupboard;
}

void UBehCheckCupboard::OnStart()
{
	Super::OnStart();
	if (m_pCupboard)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pCupboard, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehCheckCupboard::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_AFRAID:
		CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.Choke, 1, false);
		SetState(EBehaviorState::BS_WAIT);
		break;
	case EBehaviorState::BS_WAIT:
		m_pHuman->Die(m_pSosed->GetMesh()->GetBoneLocation(TEXT("FC_eye_R")));
		SetState(EBehaviorState::BS_CLOSE);
		break;
	case EBehaviorState::BS_MOVE:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->RotationToPoint(m_pCupboard->GetActorLocation());
			CreateBehavior<UBehAnim>(this)->FastInit(m_pCupboard->m_pAnimOpen, 1, false);
			SetState(EBehaviorState::BS_OPEN);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_OPEN:
		if (m_pHuman && m_pHuman->GetState() == EHumanState::ES_CUPBOARD && m_pHuman->GetCupboard() == m_pCupboard)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.Afraid, 1, false);
			SetState(EBehaviorState::BS_AFRAID);
		}
		else
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pCupboard->m_pAnimClose, 1, true);
			SetState(EBehaviorState::BS_CLOSE);
		}
		break;
	case EBehaviorState::BS_CLOSE:
		Finish(eExitCode);
		break;
	default:
		break;
	}
}

bool UBehCheckCupboard::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (m_eState == EBehaviorState::BS_OPEN)
	{
		if (pAnimation == m_pCupboard->m_pAnimOpen)
		{
			m_pCupboard->SetDoorState(EDoorState::DS_OPENING);
			return true;
		}
	}
	else if (m_eState == EBehaviorState::BS_CLOSE)
	{
		if (pAnimation == m_pCupboard->m_pAnimClose)
		{
			m_pCupboard->SetDoorState(EDoorState::DS_CLOSING);
			return true;
		}
	}
	return false;
}

void UBehCheckCupboard::OnDestroy()
{
	m_pSosed->ResetAnims();
}
