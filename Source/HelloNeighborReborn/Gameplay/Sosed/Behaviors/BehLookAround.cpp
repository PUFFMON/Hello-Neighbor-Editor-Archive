#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehLookAround::UBehLookAround()
	: m_bTurn(false)
{
	m_strName = TEXT("BehLookAround");
}

void UBehLookAround::OnDestroy()
{
	m_pSosed->ResetAnimation();
	m_pSosed->OnSeeHuman.Remove(m_hSeeHuman);
}

void UBehLookAround::OnStart()
{
	m_nState = 19;
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.LookAround;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_hSeeHuman = m_pSosed->OnSeeHuman.AddUObject(this, &UBehLookAround::OnVisibleHuman);
}

void UBehLookAround::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 19)
	{
		if (m_bTurn)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.LookAround;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			GetHuman();
			m_pSosed->SetAngle(m_pSosed->GetActorRotation().Yaw + 180.0f);
			m_nState = 21;
			return;
		}
	}
	else if (m_nState != 21)
	{
		return;
	}
	m_eExitCode = SUCCESS_CODE;
}

void UBehLookAround::OnVisibleHuman(AHuman* pHuman)
{
	for (int32 i = m_pSosed->m_Behaviors.Num() - 1; i > 0; i--)
	{
		UBehavior* pBehavior = m_pSosed->m_Behaviors[i];
		pBehavior->m_eExitCode = BREAK_CODE;
		if (pBehavior == this)
		{
			return;
		}
	}
}
