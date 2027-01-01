// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehStun.h"
#include "Gameplay/Sosed/Sosed.h"

UBehStun::UBehStun()
{
	SetDebugName(TEXT("Stun"));
}

UBehStun* UBehStun::FastInit(float _timer)
{
	timer = _timer;
	return this;
}

void UBehStun::OnStart()
{
	state = ES_START;
}

void UBehStun::OnDestroy()
{
	m_pSosed->ResetAnims();
}

void UBehStun::OnTick(float DeltaTime)
{
	// The original never sets m_pSubBehavior but still asks it whether it has finished. Here a missing one counts as finished.
	const bool bRunning = m_pSubBehavior && !m_pSubBehavior->IsReleased();
	timer -= DeltaTime;
	if (state == ES_START)
	{
		if (bRunning)
		{
			return;
		}
		state = ES_STUN;
	}
	if (state == ES_STUN)
	{
		if (timer > 0.0f)
		{
			return;
		}
		state = ES_END;
	}
	if (state == ES_END && !bRunning)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}
