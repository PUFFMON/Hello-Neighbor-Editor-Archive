// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehCleanObject.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehPushActor.h"

UBehCleanObject::UBehCleanObject()
{
	SetDebugName(TEXT("BehCleanObject"));
}

void UBehCleanObject::OnStart()
{
	AController* SensorController = m_pSosed->Controller;
	FCollisionQueryParams CollisionParms;
	CollisionParms.AddIgnoredActor(SensorController->GetPawn());
	UCapsuleComponent* pCapsule = m_pSosed->GetCapsuleComponent();
	const FVector ViewPoint = pCapsule->Bounds.Origin + FVector(0.0f, 0.0f, pCapsule->GetScaledCapsuleHalfHeight());
	const FRotator ViewRotation = m_pSosed->GetActorRotation();
	const float Yaws[3] = { 0.0f, 30.0f, -30.0f };
	for (int32 i = 0; i < 3 && !m_pObject; ++i)
	{
		const FVector vDir = FRotator(ViewRotation.Pitch - 35.0f, ViewRotation.Yaw + Yaws[i], ViewRotation.Roll).Vector();
		FHitResult hit;
		if (GetWorld()->LineTraceSingleByChannel(hit, ViewPoint, ViewPoint + vDir * 300.0f, ECC_PhysicsBody, CollisionParms))
		{
			m_pObject = CheckObject(hit);
		}
	}
	if (m_pObject)
	{
		CreateBehavior<UBehPushActor>(this)->Initialize(m_pObject);
		SetState(EBehaviorState::BS_ACTION);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

AFlatActor* UBehCleanObject::CheckObject(const FHitResult& hit)
{
	AFlatActor* pObject = Cast<AFlatActor>(hit.GetActor());
	if (pObject && hit.GetComponent()->Mobility == EComponentMobility::Movable && !pObject->IsA<ADoor>())
	{
		return pObject;
	}
	return nullptr;
}

void UBehCleanObject::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode != EBehaviorExitCode::CODE_DESTROY)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

void UBehCleanObject::OnDestroy()
{
	m_pSosed->ResetAnims();
}
