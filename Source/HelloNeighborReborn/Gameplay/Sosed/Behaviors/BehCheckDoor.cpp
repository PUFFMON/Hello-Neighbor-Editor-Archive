#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehCheckDoor.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehCheckDoor::UBehCheckDoor()
	: m_pDoor(NULL)
{
	m_strName = TEXT("BehCheckDoor");
}

void UBehCheckDoor::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehCheckDoor::OnStart()
{
	if (m_pDoor)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pDoor;
		pMove->m_fYaw = 360.0f;
		pMove->m_bNoForced = true;
		m_nState = 4;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehCheckDoor::OnReturn(EExitCode eExitCode)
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
		// (the original build hands RotateTo a vector it never sets, what the door's parts gave in the build before)
		m_pSosed->RotateTo(m_pDoor->GetActorLocation());
		// through the door: the front side, unless he faces the other way
		FVector vDirection = m_pDoor->GetFrontVector();
		if ((vDirection | m_pSosed->GetActorRotation().Vector()) < 0.5f)
		{
			vDirection = -vDirection;
		}
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		vDirection *= 200.0f;
		pMove->m_vLocation = m_pDoor->GetActorLocation() + vDirection;
		pMove->m_fYaw = 360.0f;
		m_nState = 36;
	}
	else if (m_nState == 24)
	{
		m_eExitCode = eExitCode;
	}
	else if (m_nState == 36)
	{
		CreateBehavior<UBehLookAround>(this);
		m_nState = 24;
	}
}
