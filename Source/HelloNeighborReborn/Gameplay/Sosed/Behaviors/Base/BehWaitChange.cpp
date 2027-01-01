// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWaitChange.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Switcher.h"

UBehWaitChange::UBehWaitChange()
{
	SetDebugName(TEXT("WaitChange"));
}

UBehWaitChange* UBehWaitChange::FastInit(AFlatActor* pTarget)
{
	pMechanic = Cast<AMechanic>(pTarget);
	pStand = Cast<AStand>(pTarget);
	pDoor = Cast<ADoor>(pTarget);
	pSwitcher = Cast<ASwitcher>(pTarget);
	if (pMechanic)
	{
		wasClosed.SetNum(1);
		wasClosed[0] = pMechanic->IsClosed() || pMechanic->IsClosing();
	}
	else if (pStand)
	{
		wasClosed.SetNum(pStand->GetPartsCount());
		for (int32 i = 0; i < wasClosed.Num(); ++i)
		{
			wasClosed[i] = pStand->IsClosed(i) || pStand->IsClosing(i);
		}
	}
	else if (!pDoor && pSwitcher)
	{
		wasClosed.SetNum(1);
		wasClosed[0] = pSwitcher->IsOffed() || pSwitcher->IsOffing();
	}
	return this;
}

void UBehWaitChange::OnStart()
{
}

void UBehWaitChange::OnTick(float DeltaTime)
{
	if (pMechanic)
	{
		if ((pMechanic->IsClosed() && !wasClosed[0]) || (pMechanic->IsOpened() && wasClosed[0]))
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
	}
	else if (pSwitcher)
	{
		if ((pSwitcher->IsOffed() && !wasClosed[0]) || (pSwitcher->IsOned() && wasClosed[0]))
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
	}
	else if (pStand)
	{
		bool bWait = wasClosed.Num() > 0;
		for (int32 i = 0; i < wasClosed.Num(); ++i)
		{
			if (wasClosed[i] != pStand->IsOpened(i))
			{
				bWait = false;
				break;
			}
		}
		if (!bWait)
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
	}
}
