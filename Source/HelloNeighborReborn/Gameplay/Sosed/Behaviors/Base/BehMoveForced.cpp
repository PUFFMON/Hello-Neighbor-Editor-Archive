// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveForced.h"
#include "Gameplay/Sosed/Sosed.h"

UBehMoveForced::UBehMoveForced()
{
	SetDebugName(TEXT("BehMoveForced"));
}

UBehMoveForced* UBehMoveForced::FastInit(const FVector& _location, float _rotationYaw)
{
	m_vPos = _location;
	m_fRotYaw = _rotationYaw;
	return this;
}

void UBehMoveForced::OnDestroy()
{
	m_pSosed->GetMovementComponent()->Activate(false);
}

void UBehMoveForced::OnStart()
{
	m_pSosed->SetActorRotationYaw((m_vPos - m_pSosed->GetActorLocation()).GetSafeNormal2D().Rotation().Yaw);
	m_pSosed->GetMovementComponent()->Deactivate();
}

void UBehMoveForced::OnTick(float DeltaTime)
{
	const float localSpeed = DeltaTime * m_pSosed->GetCharacterMovement()->MaxWalkSpeed;
	const FVector location = m_pSosed->GetActorLocation();
	if (localSpeed >= FVector::Dist2D(location, m_vPos))
	{
		m_pSosed->SetActorLocation(FVector(m_vPos.X, m_vPos.Y, location.Z));
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else
	{
		m_pSosed->SetActorLocation(location + (m_vPos - location).GetSafeNormal2D() * localSpeed);
	}
}

FVector UBehMoveForced::OnGetVelocity()
{
	return m_pSosed->GetActorRotation().Vector() * m_pSosed->GetCharacterMovement()->MaxWalkSpeed;
}
