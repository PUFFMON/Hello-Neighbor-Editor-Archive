#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehSetBucket.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehSetBucket::UBehSetBucket()
	: m_pDoor(NULL)
	, m_fTime(0.0f)
{
	m_strName = TEXT("BehSetBucket");
}

void UBehSetBucket::OnStart()
{
	if (!m_pDoor)
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_vLocation = m_pDoor->GetLeftPoint();
	pMove->m_fYaw = 360.0f;
	m_nState = 49;
}

void UBehSetBucket::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE || m_nState != 49)
	{
		return;
	}
	if (eExitCode != SUCCESS_CODE)
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	m_pSosed->RotateTo(m_pDoor->GetActorLocation());
	if (m_pDoor->GetDoorState() != EDoorState::DS_CLOSE)
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pDoor->m_pAnimFrontClose;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = true;
		m_nState = 13;
		return;
	}
	m_eExitCode = m_pDoor->TrySetBucket() ? SUCCESS_CODE : FAILED_CODE;
}

void UBehSetBucket::OnTick(float DeltaTime)
{
	if (m_nState == 2)
	{
		m_fTime += DeltaTime;
		if (m_pDoor->GetDoorState() == EDoorState::DS_CLOSE)
		{
			m_nState = 24;
			m_eExitCode = m_pDoor->TrySetBucket() ? SUCCESS_CODE : FAILED_CODE;
		}
		else if (m_fTime > 5.0f)
		{
			m_eExitCode = FAILED_CODE;
			m_nState = 24;
		}
	}
	else if (m_nState == 13)
	{
		m_eExitCode = FAILED_CODE;
	}
}

bool UBehSetBucket::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (m_nState == 13 && pAnimation == m_pDoor->m_pAnimFrontClose)
	{
		m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
		m_nState = 2;
		m_fTime = 0.0f;
		return true;
	}
	return false;
}
