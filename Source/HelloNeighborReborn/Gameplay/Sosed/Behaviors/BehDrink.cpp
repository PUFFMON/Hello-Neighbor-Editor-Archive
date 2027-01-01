#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehDrink.h"
#include "Gameplay/Objects/Drink.h"
#include "Gameplay/Sosed/Behaviors/BehRestore.h"
#include "Gameplay/Sosed/Behaviors/BehSleep.h"
#include "Gameplay/Sosed/Behaviors/BehTake.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehDrink::UBehDrink()
	: m_pDrink(NULL)
	, m_fTime(7.0f)
{
	m_strName = TEXT("BehDrink");
}

void UBehDrink::OnDestroy()
{
	m_pSosed->ResetAnimation();
	if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Drink)
	{
		m_pSosed->AudioComponent->Stop();
	}
}

void UBehDrink::OnStart()
{
	if (m_pDrink)
	{
		CreateBehavior<UBehTake>(this)->FastInit(m_pDrink, ESosedSocket::SS_Hand);
		m_nState = 4;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehDrink::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

void UBehDrink::OnReturn(EExitCode eExitCode)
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
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pDrink->m_pAnimStartDrink;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 23;
		return;
	}
	if (m_nState == 23)
	{
		if (m_fTime <= 0.0f)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pDrink->m_pAnimEndDrink;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Drink)
			{
				m_pSosed->AudioComponent->Stop();
			}
			m_nState = 24;
			return;
		}
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pDrink->m_pAnimLoopDrink;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		pAnim->m_bTickParent = true;
		m_pSosed->AudioComponent->SetSound(m_pSosed->Sounds.Drink);
		m_pSosed->AudioComponent->Play();
		return;
	}
	if (m_nState == 24)
	{
		// the drink put back
		m_pSosed->ResetAnimation();
		CreateBehavior<UBehRestore>(this)->m_pObject = m_pDrink;
		m_nState = 25;
		return;
	}
	if (m_nState == 25)
	{
		if (m_pDrink->IsHypnotic())
		{
			CreateBehavior<UBehSleep>(this);
			m_nState = 26;
			return;
		}
	}
	else if (m_nState != 26)
	{
		return;
	}
	m_eExitCode = SUCCESS_CODE;
}
