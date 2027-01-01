#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehRadio.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehRadio::UBehRadio()
	: m_pRadio(NULL)
{
	m_strName = TEXT("BehRadio");
}

void UBehRadio::OnStart()
{
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_pTarget = m_pRadio;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

void UBehRadio::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehRadio::OnTick(float DeltaTime)
{
}

void UBehRadio::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE || m_nState != 4)
	{
		return;
	}
	if (eExitCode != SUCCESS_CODE)
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	m_pSosed->RotateTo(m_pRadio->GetActorLocation());
	// away from its place: carried back
	if ((m_pRadio->m_StartTransform.GetLocation() - m_pRadio->GetActorLocation()).Size() >= 10.0f)
	{
		m_pSosed->TakeObject(ESosedSocket::SS_Hand, m_pRadio);
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_vLocation = m_pRadio->m_StartTransform.GetLocation();
		pMove->m_fYaw = 360.0f;
		m_nState = 14;
		return;
	}
	if (m_pRadio->m_eState != RADIO_OFF)
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pRadio->AnimOnOff;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = true;
	m_nState = 19;
}
