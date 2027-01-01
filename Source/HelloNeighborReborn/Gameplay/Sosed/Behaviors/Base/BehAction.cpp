// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAction.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWaitChange.h"

UBehAction::UBehAction()
{
	SetDebugName(TEXT("BehAction"));
}

UBehAction* UBehAction::FastInit(AFlatActor* _pTarget, AMechanic* _pMechanic)
{
	pTarget = _pTarget;
	pMechanic = _pMechanic;
	return this;
}

void UBehAction::OnStart()
{
	CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.OpenDoor, 1, true);
	SetState(EBehaviorState::BS_ACTION);
}

void UBehAction::OnRelease(EBehaviorExitCode eExitCode)
{
	if (GetState() == EBehaviorState::BS_WAIT)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else if (GetState() == EBehaviorState::BS_ACTION)
	{
		if (pMechanic)
		{
			CreateBehavior<UBehWaitChange>(this)->FastInit(pMechanic);
			SetState(EBehaviorState::BS_WAIT);
		}
		else if (pTarget->IsA<ASwitcher>())
		{
			CreateBehavior<UBehWaitChange>(this)->FastInit(pTarget);
			SetState(EBehaviorState::BS_WAIT);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
		pTarget->OnAction(m_pSosed, nullptr);
	}
}
