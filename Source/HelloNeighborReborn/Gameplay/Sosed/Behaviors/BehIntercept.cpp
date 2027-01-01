#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehIntercept.h"
#include "Gameplay/Human/Human.h"

UBehIntercept::UBehIntercept()
{
	m_strName = TEXT("BehIntercept");
	m_eClassType = BEH_INTERCEPT;
}

void UBehIntercept::OnReturn(EExitCode eExitCode)
{
	m_pSosed->Jump();
	m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
	m_pSosed->ResetAnimation();
}

void UBehIntercept::OnStart()
{
	m_vProgressLocation = m_pSosed->GetActorLocation();
	m_fProgressTime = 0.0f;
	if (!m_pSosed->IsTargetReachable())
	{
		m_eExitCode = SUCCESS_CODE;
	}
	m_pSosed->ResetAnimation();
}

void UBehIntercept::OnTick(float DeltaTime)
{
	if (IsReleased())
	{
		return;
	}
	m_fProgressTime += DeltaTime;
	if (m_fProgressTime >= 1.0f)
	{
		const FVector Location = m_pSosed->GetActorLocation();
		if ((Location - m_vProgressLocation).Size2D() < 20.0f &&
			(Location - m_pHuman->GetActorLocation()).Size2D() > 120.0f)
		{
			m_pSosed->m_fDirectChaseRetryTime = GetWorld()->GetTimeSeconds() + 5.0f;
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_vProgressLocation = Location;
		m_fProgressTime = 0.0f;
	}
	if (!m_pSosed->IsTargetReachable())
	{
		m_eExitCode = SUCCESS_CODE;
		return;
	}
	FVector vDirection = (m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).GetSafeNormal();
	m_pSosed->SetAngle(vDirection.ToOrientationRotator().Yaw);
	m_pSosed->AddMovementInput(vDirection);
}
