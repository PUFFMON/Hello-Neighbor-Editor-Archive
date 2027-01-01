#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWaitChange.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Objects/Switcher.h"

UBehWaitChange::UBehWaitChange()
{
	m_strName = TEXT("WaitChange");
}

UBehWaitChange* UBehWaitChange::FastInit(AFlatActor* pTarget)
{
	pMechanic = Cast<AMechanic>(pTarget);
	pStand = Cast<AStand>(pTarget);
	pDoor = Cast<ADoor>(pTarget);
	pSwitcher = Cast<ASwitcher>(pTarget);
	check(pMechanic || pStand || pDoor || pSwitcher);
	if (pMechanic)
	{
		m_States.SetNum(1);
		m_States[0] = pMechanic->IsClosing();
	}
	else if (pStand)
	{
		m_States.SetNum(pStand->GetPartsCount());
		for (int32 i = 0; i < m_States.Num(); i++)
		{
			m_States[i] = pStand->IsClosing(i);
		}
	}
	else if (!pDoor && pSwitcher)
	{
		m_States.SetNum(1);
		m_States[0] = pSwitcher->IsOffOrTurningOff();
	}
	return this;
}


void UBehWaitChange::OnTick(float DeltaTime)
{
	if (pMechanic)
	{
		// closed once it was open, or open once it was closed
		if ((pMechanic->IsClosed() && !m_States[0]) || (pMechanic->IsOpen() && m_States[0]))
		{
			m_eExitCode = SUCCESS_CODE;
		}
	}
	else if (pSwitcher)
	{
		if ((pSwitcher->IsOff() && !m_States[0]) || (pSwitcher->IsOn() && m_States[0]))
		{
			m_eExitCode = SUCCESS_CODE;
		}
	}
	else if (pStand)
	{
		// (no parts: done at once)
		bool bSame = false;
		for (int32 i = 0; i < m_States.Num(); i++)
		{
			bSame = m_States[i] == pStand->IsOpen(i);
			if (!bSame)
			{
				break;
			}
		}
		if (!bSame)
		{
			m_eExitCode = SUCCESS_CODE;
		}
	}
}
