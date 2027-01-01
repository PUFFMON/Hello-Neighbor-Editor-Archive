#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehCheckCupboard.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehCheckCupboard::UBehCheckCupboard()
	: m_pCupboard(NULL)
{
	m_strName = TEXT("BehCheckCupboard");
}

void UBehCheckCupboard::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehCheckCupboard::OnStart()
{
	if (m_pCupboard)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pCupboard;
		pMove->m_fYaw = 360.0f;
		pMove->m_bNoForced = true;
		m_nState = 4;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehCheckCupboard::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 2:
		m_pHuman->Die(m_pSosed->GetMesh()->GetBoneLocation(TEXT("FC_eye_R")));
		m_nState = 19;
		break;
	case 4:
	{
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_pSosed->RotateTo(m_pCupboard->GetActorLocation());
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pCupboard->m_pAnimOpen;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 18;
		break;
	}
	case 18:
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_nCount = 1;
		if (m_pHuman && m_pHuman->GetState() == 2 && m_pHuman->GetCupboard() == m_pCupboard)
		{
			pAnim->m_pAnimation = m_pSosed->Animations.Afraid;
			pAnim->m_bRestore = false;
			m_nState = 33;
		}
		else
		{
			pAnim->m_pAnimation = m_pCupboard->m_pAnimClose;
			pAnim->m_bRestore = true;
			m_nState = 19;
		}
		break;
	}
	case 19:
		m_eExitCode = eExitCode;
		break;
	case 33:
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.Choke;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 2;
		break;
	}
	}
}

bool UBehCheckCupboard::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (m_nState == 18 && pAnimation == m_pCupboard->m_pAnimOpen)
	{
		m_pCupboard->SetDoorState(EDoorState::DS_OPENING);
		return true;
	}
	if (m_nState == 19 && pAnimation == m_pCupboard->m_pAnimClose)
	{
		m_pCupboard->SetDoorState(EDoorState::DS_CLOSING);
		return true;
	}
	return false;
}
