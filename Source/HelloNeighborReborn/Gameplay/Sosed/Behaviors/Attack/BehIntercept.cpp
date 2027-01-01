// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehIntercept.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Human/Human.h"

UBehIntercept::UBehIntercept()
{
	SetDebugName(TEXT("BehIntercept"));
	SetClassType(EBehaviorClassType::BEH_INTERCEPT);
}

void UBehIntercept::OnStart()
{
	Super::OnStart();
	if (!m_pSosed->IsTraceCapsuleToHuman())
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	m_pSosed->ResetAnims();
}

void UBehIntercept::OnTick(float deltaTime)
{
	if (m_eExitCode != EBehaviorExitCode::UNKNOWN_CODE)
	{
		return;
	}
	if (m_pSosed->IsTraceCapsuleToHuman())
	{
		const FVector direction = (m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation()).GetSafeNormal();
		m_pSosed->SetActorRotationYaw(direction.Rotation().Yaw);
		m_pSosed->AddMovementInput(direction, 1.0f, false);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

void UBehIntercept::OnRelease(EBehaviorExitCode eExitCode)
{
	m_pSosed->Jump();
	m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
	m_pSosed->ResetAnims();
}
