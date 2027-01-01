// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehTake.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWaitChange.h"

UBehTake::UBehTake()
{
	SetDebugName(TEXT("BehTake"));
	pTargetActor = nullptr;
}

UBehTake* UBehTake::FastInit(AFlatActor* _pTargetActor, ESosedSocket _socket)
{
	pTargetActor = _pTargetActor;
	socket = _socket;
	return this;
}

void UBehTake::OnStart()
{
	pStand = CheckStand(pTargetActor);
	if (pStand)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(pStand, 360.0f);
		SetState(EBehaviorState::BS_TO_STAND);
	}
	else
	{
		CreateBehavior<UBehMove>(this)->FastInit2(pTargetActor, 360.0f);
		SetState(EBehaviorState::BS_TO_TARGET);
	}
}

void UBehTake::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (GetState())
	{
	case EBehaviorState::BS_TO_TARGET:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->TakeObject(socket, pTargetActor);
			Finish(EBehaviorExitCode::CODE_OK);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_TO_STAND:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			pStand->Open();
			CreateBehavior<UBehWaitChange>(this)->FastInit(pStand);
			SetState(EBehaviorState::BS_OPEN);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_OPEN:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->TakeObject(socket, pTargetActor);
			pStand->Close();
			CreateBehavior<UBehWaitChange>(this)->FastInit(pStand);
			SetState(EBehaviorState::BS_CLOSE);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_CLOSE:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	default:
		break;
	}
}

AStand* UBehTake::CheckStand(AFlatActor* pObject)
{
	for (TObjectIterator<AStand> it; it; ++it)
	{
		if (it->IsActorInitialized() && it->GetPrimitiveComponent()->Bounds.GetBox().IsInside(pObject->GetCenter()))
		{
			return *it;
		}
	}
	return nullptr;
}
