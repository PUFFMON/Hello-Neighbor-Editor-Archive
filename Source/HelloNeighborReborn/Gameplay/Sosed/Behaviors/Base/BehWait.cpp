// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"

UBehWait::UBehWait()
{
	m_fTimer = 0.0f;
	SetDebugName(TEXT("BehWait"));
}

void UBehWait::Initialize(float fDelay)
{
	m_fTimer = fDelay;
}

void UBehWait::OnTick(float DeltaTime)
{
	m_fTimer -= DeltaTime;
	if (m_fTimer <= 0.0f)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}
