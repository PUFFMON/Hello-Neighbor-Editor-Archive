#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"

UBehMoveDir::UBehMoveDir()
{
	m_strName = TEXT("MoveDir");
}

UBehMoveDir* UBehMoveDir::FastInit(const FVector& location, float rotationYaw)
{
	m_vLocation = location;
	m_fYaw = rotationYaw;
	return this;
}

void UBehMoveDir::OnStart()
{
	// the location on the floor below it
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pSosed);
	if (m_pSosed->GetWorld()->LineTraceSingleByChannel(Hit, m_vLocation, m_vLocation - FVector(0.0f, 0.0f, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 2.0f), ECC_PhysicsBody, Params))
	{
		m_vLocation = Hit.ImpactPoint + FVector(0.0f, 0.0f, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	}
	FVector vDelta = m_vLocation - m_pSosed->GetActorLocation();
	m_pSosed->SetActorRotation(FRotator(m_pSosed->GetActorRotation().Pitch, vDelta.GetSafeNormal().ToOrientationRotator().Yaw, m_pSosed->GetActorRotation().Roll));
	m_vLastDelta = vDelta;
	m_pSosed->AddMovementInput(vDelta.GetSafeNormal());
	m_fStuckTime = 0.0f;
}

void UBehMoveDir::OnTick(float DeltaTime)
{
	FVector vDelta = m_vLocation - m_pSosed->GetActorLocation();
	float fDistance = vDelta.Size2D();
	// past the location, or stuck
	if (m_vLastDelta.Size2D() < fDistance || m_fStuckTime >= 2.0f)
	{
		m_pSosed->SetActorLocation(m_vLocation);
		if (m_fYaw < 360.0f)
		{
			m_pSosed->SetAngle(m_fYaw);
		}
		m_eExitCode = SUCCESS_CODE;
		return;
	}
	if (fDistance == m_vLastDelta.Size2D())
	{
		m_fStuckTime += DeltaTime;
	}
	else
	{
		m_fStuckTime = 0.0f;
	}
	m_vLastDelta = vDelta;
	m_pSosed->AddMovementInput(vDelta.GetSafeNormal());
}
