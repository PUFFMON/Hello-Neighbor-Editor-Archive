#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveForced.h"

UBehMoveForced::UBehMoveForced()
{
	m_strName = TEXT("BehMoveForced");
}

UBehMoveForced* UBehMoveForced::FastInit(const FVector& location, float rotationYaw)
{
	m_vLocation = location;
	m_fYaw = rotationYaw;
	return this;
}

void UBehMoveForced::OnStart()
{
	m_pSosed->SetAngle((m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
	m_pSosed->GetMovementComponent()->Deactivate();
}

void UBehMoveForced::OnDestroy()
{
	m_pSosed->GetMovementComponent()->Activate();
}

void UBehMoveForced::OnTick(float DeltaTime)
{
	float fStep = DeltaTime * m_pSosed->GetCharacterMovement()->MaxWalkSpeed;
	if (fStep < (m_pSosed->GetActorLocation() - m_vLocation).Size2D())
	{
		FVector vDirection = m_vLocation - m_pSosed->GetActorLocation();
		vDirection.Z = 0.0f;
		vDirection.Normalize();
		m_pSosed->SetActorLocation(m_pSosed->GetActorLocation() + vDirection * fStep);
	}
	else
	{
		m_pSosed->SetActorLocation(FVector(m_vLocation.X, m_vLocation.Y, m_pSosed->GetActorLocation().Z));
		m_eExitCode = SUCCESS_CODE;
	}
}

FVector UBehMoveForced::OnGetSpeed()
{
	return m_pSosed->GetActorRotation().Vector() * m_pSosed->GetCharacterMovement()->MaxWalkSpeed;
}
