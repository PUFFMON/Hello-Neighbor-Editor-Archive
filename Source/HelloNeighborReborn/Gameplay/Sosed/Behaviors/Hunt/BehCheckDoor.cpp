// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckDoor.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehLookAround.h"

UBehCheckDoor::UBehCheckDoor()
{
	m_pDoor = nullptr;
	SetDebugName(TEXT("BehCheckDoor"));
}

void UBehCheckDoor::Initialize(ADoor* pDoor)
{
	m_pDoor = pDoor;
}

void UBehCheckDoor::OnStart()
{
	Super::OnStart();
	if (m_pDoor)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pDoor, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehCheckDoor::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			const FVector vPosDoor = m_pDoor->GetActorLocation();
			m_pSosed->RotationToPoint(vPosDoor);
			FVector vDirDoor = m_pDoor->GetWorldDirectionOpen();
			const FVector vDirSosed = m_pSosed->GetActorRotation().Vector();
			if (FVector::DotProduct(vDirDoor, vDirSosed) < 0.5f)
			{
				vDirDoor = -vDirDoor;
			}
			CreateBehavior<UBehMove>(this)->FastInit(vPosDoor + vDirDoor * 200.0f, 360.0f);
			SetState(EBehaviorState::BS_LOOKAROUND);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_LOOKAROUND:
		CreateBehavior<UBehLookAround>(this);
		SetState(EBehaviorState::BS_END);
		break;
	case EBehaviorState::BS_END:
		Finish(eExitCode);
		break;
	default:
		break;
	}
}

void UBehCheckDoor::OnDestroy()
{
	m_pSosed->ResetAnims();
}
