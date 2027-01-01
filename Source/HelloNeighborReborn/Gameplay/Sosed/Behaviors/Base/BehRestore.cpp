// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehRestore.h"
#include "Framework/Util.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehTake.h"

UBehRestore::UBehRestore()
{
	SetDebugName(TEXT("BehRestore"));
	pObject = nullptr;
}

UBehRestore* UBehRestore::FastInit(AFlatActor* _pObject)
{
	pObject = _pObject;
	return this;
}

void UBehRestore::OnStart()
{
	if (pObject == m_pSosed->GetFromSocket(ESosedSocket::SS_Hand) || pObject == m_pSosed->GetFromSocket(ESosedSocket::SS_Belt))
	{
		// the original gives this move no destination
		CreateBehavior<UBehMove>(this);
		SetState(EBehaviorState::BS_MOVE_OBJECT);
	}
	else
	{
		CreateBehavior<UBehTake>(this)->FastInit(pObject);
		SetState(EBehaviorState::BS_TAKE_OBJECT);
	}
}

void UBehRestore::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (GetState() == EBehaviorState::BS_TAKE_OBJECT)
	{
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			CreateBehavior<UBehMove>(this);
			SetState(EBehaviorState::BS_MOVE_OBJECT);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
	}
	else if (GetState() == EBehaviorState::BS_MOVE_OBJECT)
	{
		m_pSosed->DropObject(pObject);
		Finish(eExitCode == EBehaviorExitCode::CODE_OK ? EBehaviorExitCode::CODE_OK : EBehaviorExitCode::CODE_FAILED);
	}
}
