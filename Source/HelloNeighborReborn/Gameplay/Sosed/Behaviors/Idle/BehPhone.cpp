// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehPhone.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWait.h"

UBehPhone::UBehPhone()
{
	pHandset = nullptr;
	SetDebugName(TEXT("BehPhone"));
}

UBehPhone* UBehPhone::FastInit(AHandset* _pHandset)
{
	pHandset = _pHandset;
	return this;
}

void UBehPhone::OnStart()
{
	Super::OnStart();
	SetState(EBehaviorState::BS_MOVE);
	CreateBehavior<UBehMove>(this)->FastInit2(pHandset, 360.0f);
}

void UBehPhone::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_MOVE)
	{
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			CreateBehavior<UBehWait>(this)->Initialize(1.0f);
			GetSosed()->TakeObject(ESosedSocket::SS_Hand, pHandset);
			SetState(EBehaviorState::BS_WAIT);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
	}
	else if (m_eState == EBehaviorState::BS_WAIT)
	{
		GetSosed()->DropObject(pHandset);
		pHandset->BaseMode();
		Finish(EBehaviorExitCode::CODE_OK);
	}
}
