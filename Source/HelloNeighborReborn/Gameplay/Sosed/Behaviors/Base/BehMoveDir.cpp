// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"
#include "Gameplay/Sosed/Sosed.h"

UBehMoveDir::UBehMoveDir()
{
	m_fNotMovingTime = 0.0f;
	SetDebugName(TEXT("MoveDir"));
}

void UBehMoveDir::Initialize(const FVector& vLocation)
{
	m_vLocation = vLocation;
}

void UBehMoveDir::OnStart()
{
	const float fHalfHeight = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(m_pSosed);
	if (m_pSosed->GetWorld()->LineTraceSingleByChannel(hit, m_vLocation, m_vLocation - FVector(0.0f, 0.0f, fHalfHeight * 2.0f), ECC_PhysicsBody, params))
	{
		m_vLocation = hit.ImpactPoint + FVector(0.0f, 0.0f, fHalfHeight);
	}
	const FVector vDir = (m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal();
	m_vPrevPos = m_pSosed->GetActorLocation();
	FRotator rotation = m_pSosed->GetActorRotation();
	rotation.Yaw = vDir.Rotation().Yaw;
	m_pSosed->SetActorRotation(rotation);
	m_pSosed->AddMovementInput(vDir, 1.0f, false);
}

void UBehMoveDir::OnTick(float DeltaTime)
{
	const FVector vPosSosed = m_pSosed->GetActorLocation();
	const FVector vDir = (m_vLocation - vPosSosed).GetSafeNormal2D();
	const float fDistance = FVector::Dist2D(m_vLocation, vPosSosed);
	if (fDistance >= 15.0f && m_fNotMovingTime < 2.0f)
	{
		m_fNotMovingTime = FVector::Dist2D(m_vPrevPos, vPosSosed) > 5.0f ? 0.0f : m_fNotMovingTime + DeltaTime;
		m_vPrevPos = vPosSosed;
		m_pSosed->AddMovementInput(vDir, 1.0f, false);
		return;
	}
	m_pSosed->SetActorLocation(FVector(m_vLocation.X, m_vLocation.Y, vPosSosed.Z));
	Finish(fDistance < 15.0f ? EBehaviorExitCode::CODE_OK : EBehaviorExitCode::CODE_FAILED);
}
