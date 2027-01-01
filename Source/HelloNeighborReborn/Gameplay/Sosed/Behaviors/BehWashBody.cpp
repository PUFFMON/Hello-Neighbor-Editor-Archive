#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehWashBody.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehWashBody::UBehWashBody()
	: m_pBath(NULL)
	, m_fTime(20.0f)
{
	m_strName = TEXT("BehWashBody");
}

bool UBehWashBody::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation != m_pBath->AnimBathOpenTap && pAnimation != m_pBath->AnimBathCloseTap)
	{
		return false;
	}
	m_pBath->EventAnimNotify(pNotify, pAnimation);
	return true;
}

void UBehWashBody::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehWashBody::OnStart()
{
	if (m_pBath)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pBath;
		pMove->m_fYaw = 360.0f;
		m_nState = 0;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehWashBody::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

void UBehWashBody::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 0)
	{
		if (eExitCode == SUCCESS_CODE)
		{
			m_pSosed->RotateTo(m_pBath->GetActorLocation());
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pBath->AnimBathOpenTap;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 1;
			return;
		}
		m_eExitCode = FAILED_CODE;
	}
	else if (m_nState == 1)
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pBath->AnimBathIn;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 3;
	}
	else if (m_nState == 3)
	{
		if (m_fTime <= 0.0f)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pBath->AnimBathOut;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 4;
			return;
		}
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pBath->AnimBathWash;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		pAnim->m_bTickParent = true;
	}
	else if (m_nState == 4)
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pBath->AnimBathCloseTap;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = true;
		m_nState = 5;
	}
	else if (m_nState == 5)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
