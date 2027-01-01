#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehPhone.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"

UBehPhone::UBehPhone()
{
	m_strName = TEXT("BehPhone");
}

UBehPhone* UBehPhone::FastInit(AHandset* pHandset)
{
	m_pHandset = pHandset;
	return this;
}

void UBehPhone::OnStart()
{
	m_nState = 4;
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_pTarget = m_pHandset;
	pMove->m_fYaw = 360.0f;
}

void UBehPhone::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 2)
	{
		// the handset back on the phone
		m_pSosed->DoRelease(m_pHandset);
		m_pHandset->AttachToPhone();
		m_eExitCode = SUCCESS_CODE;
	}
	else if (m_nState == 4)
	{
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		// at the phone: the handset in his hand for a second
		CreateBehavior<UBehWait>(this)->m_fTime = 1.0f;
		m_pSosed->TakeObject(ESosedSocket::SS_Hand, m_pHandset);
		m_nState = 2;
	}
}
