#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehPushActor.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehPushActor::UBehPushActor()
{
	m_strName = TEXT("BehPushActor");
}

void UBehPushActor::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehPushActor::OnStart()
{
	m_pSosed->Controller->StopMovement();
	m_pSosed->RotateTo(m_pObject->GetActorLocation());
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.PushActor;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_nState = 24;
}

void UBehPushActor::OnReturn(EExitCode eExitCode)
{
	if (eExitCode != BREAK_CODE)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}

// The object flies off (a chair under a door's handle: off the door); it makes no noise for a while, the objects flying
// do not count as changes for a while
bool UBehPushActor::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation != m_pSosed->Animations.PushActor)
	{
		return false;
	}
	AChair* pChair = Cast<AChair>(m_pObject);
	if (pChair && pChair->m_pDoor)
	{
		pChair->m_pDoor->SetBlockChair(nullptr);
	}
	const float fRandZ = UFlatStatics::Random(300.0f);
	const float fRandY = UFlatStatics::Random(300.0f);
	const float fRandX = UFlatStatics::Random(300.0f);
	const FVector vDirection = m_pObject->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() + FVector(fRandX, fRandY, fRandZ);
	m_pObject->GetPrimitiveComponent()->SetPhysicsLinearVelocity(vDirection.GetSafeNormal() * 2000.0f);
	m_pObject->SetNoiseDelay(5.0f);
	m_pSosed->m_fFlyingDelay = 3.0f;
	return true;
}
