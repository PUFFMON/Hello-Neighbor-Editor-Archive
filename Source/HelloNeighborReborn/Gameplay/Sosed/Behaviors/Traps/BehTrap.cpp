// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehTrap.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Trap.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehTrap::UBehTrap()
{
	m_pTrap = nullptr;
	m_vPosInstallTrap = FVector::ZeroVector;
	m_vSetPoint = FVector::ZeroVector;
	m_fTimer = 2.0f;
	SetDebugName(TEXT("BehTrap"));
}

void UBehTrap::Init(ATrap* pTrap)
{
	m_pTrap = pTrap;
}

void UBehTrap::Init(const FVector& vSetPointTrap)
{
	m_vPosInstallTrap = vSetPointTrap;
}

void UBehTrap::OnStart()
{
	Super::OnStart();
	FVector vPos;
	if (!m_pTrap)
	{
		if (FindPointToSetTrap(vPos))
		{
			m_vSetPoint = vPos;
			CreateBehavior<UBehMove>(this)->FastInit(m_vSetPoint, 360.0f);
			SetState(EBehaviorState::BS_MOVE_TO_POINT);
		}
		else
		{
			SetState(EBehaviorState::BS_WAIT);
		}
		return;
	}
	if (m_pTrap->GetTrapState() != ETrapState::TS_CLOSE && m_pTrap->GetTrapState() != ETrapState::TS_GRAB)
	{
		Finish(EBehaviorExitCode::CODE_OK);
		return;
	}
	const FVector vTrapPos = m_pTrap->GetActorLocation();
	const FVector vSosedPos = m_pSosed->GetActorLocation();
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(m_pSosed);
	params.AddIgnoredActor(m_pTrap);
	if (!GetWorld()->LineTraceSingleByChannel(hit, vTrapPos, vSosedPos, ECollisionChannel::ECC_Visibility, params))
	{
		CreateBehavior<UBehAnim>(this)->FastInit(m_pTrap->AnimStartReload, 1, false);
		m_pSosed->RotationToPoint(vTrapPos);
		FRotator r = m_pTrap->GetActorRotation();
		r.Yaw = (vTrapPos - vSosedPos).GetSafeNormal().Rotation().Yaw;
		m_pTrap->SetActorRotation(r);
		SetState(EBehaviorState::BS_ACTION);
		return;
	}
	m_vPosInstallTrap = vTrapPos;
	if (FindPointToSetTrap(vPos))
	{
		m_vSetPoint = vPos;
		CreateBehavior<UBehMove>(this)->FastInit(m_vSetPoint, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehTrap::OnTick(float DeltaTime)
{
	if (m_eState != EBehaviorState::BS_WAIT)
	{
		return;
	}
	m_fTimer -= DeltaTime;
	FVector vPos;
	if (FindPointToSetTrap(vPos))
	{
		m_vSetPoint = vPos;
		CreateBehavior<UBehMove>(this)->FastInit(m_vSetPoint, 360.0f);
		SetState(EBehaviorState::BS_MOVE_TO_POINT);
	}
	else if (m_fTimer < 0.0f)
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
		SetState(EBehaviorState::BS_END);
	}
}

void UBehTrap::ReloadTrap()
{
	AFlatActor* pGrabObj = m_pTrap->GetTrapState() == ETrapState::TS_GRAB ? m_pTrap->GetGrabObject() : nullptr;
	if (pGrabObj)
	{
		// Throw away what the trap caught.
		m_pTrap->SetGrabObject(nullptr);
		const float fZ = RandFloat(300.0f);
		const float fY = RandFloat(300.0f);
		const float fX = RandFloat(300.0f);
		const FVector vDir = (pGrabObj->GetPrimitiveComponent()->Bounds.Origin + FVector(fX, fY, fZ)).GetSafeNormal();
		pGrabObj->GetPrimitiveComponent()->SetPhysicsLinearVelocity(vDir * 2000.0f);
		pGrabObj->SetTimeIgnoreNeighborn(5.0f);
		m_pSosed->SetTimeIgnoreMovingObject(3.0f);
	}
	m_pSosed->RotationToPoint(m_pTrap->GetActorLocation());
	CreateBehavior<UBehAnim>(this)->FastInit(m_pTrap->AnimEndReload, 1, false);
	m_pTrap->ChargeNeighbor(m_pSosed);
	SetState(EBehaviorState::BS_END);
}

bool UBehTrap::FindPointToSetTrap(FVector& vPointPos)
{
	const UCapsuleComponent* pCapsule = m_pSosed->GetCapsuleComponent();
	const float fRadius = pCapsule->GetScaledCapsuleRadius();
	const float fHalfHeight = pCapsule->GetScaledCapsuleHalfHeight();
	const FCollisionShape Capsule = FCollisionShape::MakeCapsule(fRadius, fHalfHeight);
	FVector vNavPos;
	if (!m_pSosed->ProjectPointToNavigation(m_vPosInstallTrap, vNavPos))
	{
		return false;
	}
	m_vPosInstallTrap.Z = vNavPos.Z + 5.0f;
	for (float i = 0.0f; i < 360.0f; i += 45.0f)
	{
		const FVector vDir = FRotator(0.0f, i, 0.0f).Vector();
		FVector vPos = m_vPosInstallTrap + vDir * (fRadius * 2.0f);
		vPos.Z += fHalfHeight + 5.0f;
		TArray<FOverlapResult> overlaps;
		m_pSosed->GetWorld()->OverlapMultiByChannel(overlaps, vPos, FRotator::ZeroRotator.Quaternion(), ECollisionChannel::ECC_Visibility, Capsule);
		if (overlaps.Num() == 0)
		{
			vPointPos = vPos;
			return true;
		}
	}
	return false;
}

void UBehTrap::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE_TO_POINT:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->SetActorLocation(m_vSetPoint);
			m_pSosed->RotationToPoint(m_vPosInstallTrap);
			m_pSosed->SetTrap(m_vPosInstallTrap, m_pTrap);
			if (!m_pTrap)
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
				return;
			}
			m_pTrap->LoadPost();
			FRotator r = m_pTrap->GetActorRotation();
			r.Yaw = (m_vPosInstallTrap - m_pSosed->GetActorLocation()).GetSafeNormal().Rotation().Yaw;
			m_pTrap->SetActorRotation(r);
			ReloadTrap();
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_MOVE:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			const FVector vTrapPos = m_pTrap->GetActorLocation();
			CreateBehavior<UBehAnim>(this)->FastInit(m_pTrap->AnimStartReload, 1, false);
			m_pSosed->RotationToPoint(vTrapPos);
			FRotator r = m_pTrap->GetActorRotation();
			r.Yaw = (vTrapPos - m_pSosed->GetActorLocation()).GetSafeNormal().Rotation().Yaw;
			m_pTrap->SetActorRotation(r);
			SetState(EBehaviorState::BS_ACTION);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_ACTION:
		ReloadTrap();
		break;
	case EBehaviorState::BS_END:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	default:
		break;
	}
}
