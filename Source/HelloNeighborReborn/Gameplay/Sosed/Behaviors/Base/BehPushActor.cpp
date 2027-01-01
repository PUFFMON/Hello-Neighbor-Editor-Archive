// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehPushActor.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehPushActor::UBehPushActor()
{
	SetDebugName(TEXT("BehPushActor"));
}

void UBehPushActor::Initialize(AFlatActor* pObject)
{
	m_pObject = pObject;
}

void UBehPushActor::OnStart()
{
	m_pSosed->GetController()->StopMovement();
	m_pSosed->RotationToPoint(m_pObject->GetActorLocation());
	CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.PushActor, 1, false);
	SetState(EBehaviorState::BS_END);
}

void UBehPushActor::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode != EBehaviorExitCode::CODE_DESTROY)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

bool UBehPushActor::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation != m_pSosed->Animations.PushActor)
	{
		return false;
	}
	AChair* pChair = Cast<AChair>(m_pObject);
	if (pChair && pChair->IsBlockDoor())
	{
		pChair->IsBlockDoor()->BlockChair(nullptr);
	}
	// as in the original: the direction comes from the object's place in the world
	const FVector vRandom(RandFloat(300.0f), RandFloat(300.0f), RandFloat(300.0f));
	const FVector vDirection = (m_pObject->GetPrimitiveComponent()->Bounds.Origin + vRandom).GetSafeNormal();
	m_pObject->GetPrimitiveComponent()->SetPhysicsLinearVelocity(vDirection * 2000.0f);
	m_pObject->SetTimeIgnoreNeighborn(5.0f);
	m_pSosed->SetTimeIgnoreMovingObject(3.0f);
	return true;
}

void UBehPushActor::OnDestroy()
{
	m_pSosed->ResetAnims();
}
