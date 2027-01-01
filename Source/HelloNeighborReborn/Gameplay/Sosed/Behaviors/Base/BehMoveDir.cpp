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
	m_fElapsed = 0.0f;
	m_fTimeout = FMath::Clamp(vDelta.Size2D() / FMath::Max(1.0f, m_pSosed->GetCharacterMovement()->MaxWalkSpeed) * 3.0f + 3.0f, 4.0f, 15.0f);
	m_pSosed->AddMovementInput(vDelta.GetSafeNormal());
	m_fStuckTime = 0.0f;
}

void UBehMoveDir::OnTick(float DeltaTime)
{
	m_fElapsed += DeltaTime;
	if (m_fElapsed > m_fTimeout) { m_eExitCode = FAILED_CODE; return; }
	FVector vDelta = m_vLocation - m_pSosed->GetActorLocation();
	float fDistance = vDelta.Size2D();
	if (fDistance <= 5.0f || FVector::DotProduct(vDelta.GetSafeNormal2D(), m_vLastDelta.GetSafeNormal2D()) <= 0.0f)
	{
		const FVector Target(m_vLocation.X, m_vLocation.Y, m_pSosed->GetActorLocation().Z);
		m_pSosed->SetActorLocation(Target, true);
		m_pSosed->GetCharacterMovement()->StopMovementImmediately();
		if ((m_pSosed->GetActorLocation() - Target).Size2D() > 5.0f)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		if (m_fYaw < 360.0f)
		{
			m_pSosed->SetAngle(m_fYaw);
		}
		m_eExitCode = SUCCESS_CODE;
		return;
	}
	if (m_fStuckTime >= 2.0f)
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	if (m_vLastDelta.Size2D() - fDistance < DeltaTime * 5.0f)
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
