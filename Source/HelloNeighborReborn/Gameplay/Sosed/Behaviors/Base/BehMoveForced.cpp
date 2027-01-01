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
	m_fBlockedTime = 0.0f;
	m_bMovementWasActive = m_pSosed->GetMovementComponent()->IsActive();
	m_pSosed->SetAngle((m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
	m_pSosed->GetMovementComponent()->Deactivate();
}

void UBehMoveForced::OnDestroy()
{
	if (m_bMovementWasActive) m_pSosed->GetMovementComponent()->Activate();
}

void UBehMoveForced::OnTick(float DeltaTime)
{
	const FVector Start = m_pSosed->GetActorLocation();
	const FVector Delta(m_vLocation.X - Start.X, m_vLocation.Y - Start.Y, 0.0f);
	const float Distance = Delta.Size2D();
	if (Distance <= 5.0f) { m_eExitCode = SUCCESS_CODE; return; }
	const float Step = FMath::Min(Distance, DeltaTime * m_pSosed->GetCharacterMovement()->MaxWalkSpeed);
	FHitResult Hit;
	m_pSosed->SetActorLocation(Start + Delta.GetSafeNormal() * Step, true, &Hit);
	const float Moved = (m_pSosed->GetActorLocation() - Start).Size2D();
	if (Moved < FMath::Min(1.0f, Step * 0.5f)) m_fBlockedTime += DeltaTime;
	else m_fBlockedTime = 0.0f;
	if (m_fBlockedTime >= 0.5f) m_eExitCode = FAILED_CODE;
	else if ((m_pSosed->GetActorLocation() - m_vLocation).Size2D() <= 5.0f) m_eExitCode = SUCCESS_CODE;
}

FVector UBehMoveForced::OnGetSpeed()
{
	return m_pSosed->GetActorRotation().Vector() * m_pSosed->GetCharacterMovement()->MaxWalkSpeed;
}
