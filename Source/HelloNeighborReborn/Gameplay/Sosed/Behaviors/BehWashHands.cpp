#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehWashHands.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehWashHands::UBehWashHands()
	: m_pWashStand(NULL)
	, m_fTime(10.0f)
{
	m_strName = TEXT("BehWashHands");
}

bool UBehWashHands::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation != m_pWashStand->AnimWashStart && pAnimation != m_pWashStand->AnimWashEnd)
	{
		return false;
	}
	m_pWashStand->EventAnimNotify(pNotify, pAnimation);
	return true;
}

void UBehWashHands::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehWashHands::OnStart()
{
	if (m_pWashStand)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pWashStand;
		pMove->m_fYaw = 360.0f;
		m_nState = 4;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehWashHands::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

void UBehWashHands::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 4)
	{
		if (eExitCode == SUCCESS_CODE)
		{
			m_pSosed->RotateTo(m_pWashStand->GetActorLocation());
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pWashStand->AnimWashStart;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 20;
			return;
		}
		m_eExitCode = FAILED_CODE;
	}
	else if (m_nState == 20)
	{
		if (m_fTime <= 0.0f)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pWashStand->AnimWashEnd;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 21;
			return;
		}
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pWashStand->AnimWashLoop;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		pAnim->m_bTickParent = true;
	}
	else if (m_nState == 21)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
