// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckBed.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehCheckBed::UBehCheckBed()
{
	m_pBed = nullptr;
	SetDebugName(TEXT("BehCheckBed"));
	SetClassType(EBehaviorClassType::BEH_CHECK_BED);
}

void UBehCheckBed::Initialize(ABed* pCupboard)
{
	m_pBed = pCupboard;
}

void UBehCheckBed::OnStart()
{
	Super::OnStart();
	if (m_pBed)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pBed, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehCheckBed::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_WAIT:
		m_pHuman->Die(m_pSosed->GetMesh()->GetBoneLocation(TEXT("FC_eye_R")));
		SetState(EBehaviorState::BS_CLOSE);
		break;
	case EBehaviorState::BS_SEARCH:
		if (m_pHuman && m_pHuman->GetState() == EHumanState::ES_UNDERBED && m_pHuman->GetUnderBed() == m_pBed)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pBed->AnimFoundUnderBed, 1, false);
			SetState(EBehaviorState::BS_WAIT);
		}
		else
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pBed->AnimNotFoundUnderBed, 1, true);
			SetState(EBehaviorState::BS_END);
		}
		break;
	case EBehaviorState::BS_MOVE:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->RotationToPoint(m_pBed->GetActorLocation());
			CreateBehavior<UBehAnim>(this)->FastInit(m_pBed->AnimUnderBed, 1, false);
			SetState(EBehaviorState::BS_SEARCH);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_END:
		Finish(eExitCode);
		break;
	case EBehaviorState::BS_AFRAID:
		CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.Choke, 1, false);
		SetState(EBehaviorState::BS_WAIT);
		break;
	default:
		break;
	}
}

void UBehCheckBed::OnDestroy()
{
	m_pSosed->ResetAnims();
}
