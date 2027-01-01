#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehStun.h"

UBehStun::UBehStun()
{
	m_strName = TEXT("Stun");
}

UBehStun* UBehStun::FastInit(float time)
{
	m_fTime = time;
	return this;
}

void UBehStun::OnStart()
{
	m_nState = 0;
}

void UBehStun::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehStun::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
	if (m_nState == 0)
	{
		if (GetChildBehavior()->IsReleased())
		{
			m_nState = 1;
		}
	}
	else if (m_nState == 1)
	{
		if (m_fTime <= 0.0f)
		{
			m_nState = 2;
		}
	}
	else if (m_nState == 2 && GetChildBehavior()->IsReleased())
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
