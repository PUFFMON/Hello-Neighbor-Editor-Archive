// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehSetBucket.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehSetBucket::UBehSetBucket()
{
	m_pDoor = nullptr;
	m_fTimerWait = 0.0f;
	SetDebugName(TEXT("BehSetBucket"));
}

void UBehSetBucket::Initialize(ADoor* const pDoor)
{
	m_pDoor = pDoor;
}

void UBehSetBucket::OnStart()
{
	Super::OnStart();
	if (m_pDoor)
	{
		CreateBehavior<UBehMove>(this)->FastInit(m_pDoor->GetPosLeftPointLink(), 360.0f);
		SetState(EBehaviorState::BS_MOVE_TO_POINT);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehSetBucket::OnTick(float DeltaTime)
{
	if (m_eState == EBehaviorState::BS_WAIT)
	{
		m_fTimerWait += DeltaTime;
		if (m_pDoor->IsClose())
		{
			Finish(m_pDoor->SetBucketOnDoor() ? EBehaviorExitCode::CODE_OK : EBehaviorExitCode::CODE_FAILED);
			SetState(EBehaviorState::BS_END);
		}
		else if (m_fTimerWait > 5.0f)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			SetState(EBehaviorState::BS_END);
		}
	}
	else if (m_eState == EBehaviorState::BS_WAIT_ACTION)
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

bool UBehSetBucket::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (m_eState == EBehaviorState::BS_WAIT_ACTION && pAnimation == m_pDoor->m_pAnimFrontClose)
	{
		m_pDoor->SetDoorState(EDoorState::DS_CLOSING, m_pSosed, 0.0f);
		SetState(EBehaviorState::BS_WAIT);
		m_fTimerWait = 0.0f;
		return true;
	}
	return false;
}

void UBehSetBucket::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY || m_eState != EBehaviorState::BS_MOVE_TO_POINT)
	{
		return;
	}
	if (eExitCode != EBehaviorExitCode::CODE_OK)
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
		return;
	}
	const FVector vNeedPos = m_pDoor->GetPosLeftPointLink();
	const FVector vPos = m_pSosed->GetActorLocation();
	if (FVector::Dist2D(vPos, vNeedPos) > 20.0f)
	{
		CreateBehavior<UBehMoveDir>(this)->Initialize(vNeedPos);
		SetState(EBehaviorState::BS_MOVE_TO_POINT);
		return;
	}
	m_pSosed->SetActorLocation(FVector(vNeedPos.X, vNeedPos.Y, vPos.Z));
	m_pSosed->RotationToPoint(m_pDoor->GetActorLocation());
	if (m_pDoor->IsClose())
	{
		Finish(m_pDoor->SetBucketOnDoor() ? EBehaviorExitCode::CODE_OK : EBehaviorExitCode::CODE_FAILED);
	}
	else
	{
		CreateBehavior<UBehAnim>(this)->FastInit(m_pDoor->m_pAnimFrontClose, 1, true);
		SetState(EBehaviorState::BS_WAIT_ACTION);
	}
}
