#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehCleanObject.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/BehPushActor.h"

UBehCleanObject::UBehCleanObject()
{
	m_strName = TEXT("BehCleanObject");
}

void UBehCleanObject::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

AFlatActor* UBehCleanObject::GetPushable(const FHitResult& Hit)
{
	AFlatActor* pFlat = Cast<AFlatActor>(Hit.GetActor());
	if (pFlat && Hit.GetComponent()->Mobility == EComponentMobility::Movable && !pFlat->IsA<ADoor>())
	{
		return pFlat;
	}
	return NULL;
}

void UBehCleanObject::OnStart()
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pSosed->Controller->GetPawn());
	UCapsuleComponent* pCapsule = m_pSosed->GetCapsuleComponent();
	const FVector vStart = pCapsule->Bounds.GetBox().GetCenter() + FVector(0.0f, 0.0f, pCapsule->GetScaledCapsuleHalfHeight() * 0.5f);
	const FRotator rSosed = m_pSosed->GetActorRotation();
	FHitResult Hit;
	// 35 down: ahead, 30 degrees to one side, to the other
	FRotator rLook(rSosed.Pitch - 35.0f, rSosed.Yaw, rSosed.Roll);
	if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rLook.Vector() * 300.0f, ECC_PhysicsBody, Params))
	{
		m_pObject = GetPushable(Hit);
	}
	if (!m_pObject)
	{
		rLook.Yaw = rSosed.Yaw + 30.0f;
		if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rLook.Vector() * 300.0f, ECC_PhysicsBody, Params))
		{
			m_pObject = GetPushable(Hit);
		}
		if (!m_pObject)
		{
			rLook.Yaw = rSosed.Yaw - 30.0f;
			if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + rLook.Vector() * 300.0f, ECC_PhysicsBody, Params))
			{
				m_pObject = GetPushable(Hit);
			}
			if (!m_pObject)
			{
				m_eExitCode = FAILED_CODE;
				return;
			}
		}
	}
	CreateBehavior<UBehPushActor>(this)->m_pObject = m_pObject;
	m_nState = 31;
}

void UBehCleanObject::OnReturn(EExitCode eExitCode)
{
	if (eExitCode != BREAK_CODE)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
