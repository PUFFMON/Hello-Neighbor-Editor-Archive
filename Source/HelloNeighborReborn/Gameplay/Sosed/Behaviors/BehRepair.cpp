#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehRepair.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehRepair::UBehRepair()
	: m_pTV(NULL)
{
	m_strName = TEXT("BehRepair");
}

bool UBehRepair::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (m_pTV && pAnimation == m_pTV->AnimOnOff)
	{
		m_pTV->SetTumblerState(ETumblerState::TUMBLER_OFF);
		return true;
	}
	return false;
}

void UBehRepair::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehRepair::OnStart()
{
	if (m_pTV)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pTV;
		pMove->m_fYaw = 360.0f;
		m_nState = 4;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehRepair::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 4)
	{
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		if (m_pTV)
		{
			m_pSosed->RotateTo(m_pTV->GetActorLocation());
			if ((m_pTV->m_StartTransform.GetLocation() - m_pTV->GetActorLocation()).Size() < 10.0f && m_pTV->GetTumblerState() == ETumblerState::TUMBLER_ON)
			{
				UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
				pAnim->m_pAnimation = m_pTV->AnimOnOff;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
				m_nState = 21;
				return;
			}
		}
		m_eExitCode = SUCCESS_CODE;
	}
	else if (m_nState == 21)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
