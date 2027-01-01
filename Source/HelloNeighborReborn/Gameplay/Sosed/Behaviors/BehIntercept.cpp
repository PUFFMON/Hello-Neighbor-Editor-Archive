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
	// (out of a trap)
	m_pSosed->Jump();
	m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
	m_pSosed->ResetAnimation();
}

void UBehIntercept::OnStart()
{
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
	if (!m_pSosed->IsTargetReachable())
	{
		m_eExitCode = SUCCESS_CODE;
		return;
	}
	FVector vDirection = (m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).GetSafeNormal();
	m_pSosed->SetAngle(vDirection.ToOrientationRotator().Yaw);
	m_pSosed->AddMovementInput(vDirection);
}
