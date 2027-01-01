#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"

UBehWait::UBehWait()
	: m_fTime(0.0f)
{
	m_strName = TEXT("BehWait");
}

void UBehWait::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
	if (m_fTime <= 0.0f)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
