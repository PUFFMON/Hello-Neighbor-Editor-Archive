#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehStun.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Sosed.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"

UBehStun::UBehStun()
{
	m_strName = TEXT("Stun");
}

UBehStun* UBehStun::FastInit(float time)
{
	m_fTime = time;
	return this;
}

void UBehStun::OnStart()
{
	m_nState = 0;
	if (m_pSosed)
	{
		if (AAIController* pAI = Cast<AAIController>(m_pSosed->GetController())) pAI->StopMovement();
		if (m_pSosed->GetCharacterMovement()) m_pSosed->GetCharacterMovement()->StopMovementImmediately();
	}
	UAnimationAsset* pClip = LoadObject<UAnimationAsset>(nullptr, TEXT("/Game/Sosed/Animations/neighbour_lowpoly_Anim_rig_hitted.neighbour_lowpoly_Anim_rig_hitted"));
	if (!pClip && m_pSosed) pClip = m_pSosed->Animations.SlipAndFall;
	if (m_pSosed && pClip)
	{
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = pClip;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = true;
	}
}

void UBehStun::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehStun::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
	if (m_pSosed && m_pSosed->GetCharacterMovement()) { m_pSosed->GetCharacterMovement()->StopMovementImmediately(); if (AAIController* pAI = Cast<AAIController>(m_pSosed->GetController())) pAI->StopMovement(); }
	UBehavior* pChild = GetChildBehavior();
	const bool bChildDone = !pChild || pChild->IsReleased();
	if (m_nState == 0)
	{
		if (bChildDone) m_nState = 1;
	}
	else if (m_nState == 1)
	{
		if (m_fTime <= 0.0f) m_nState = 2;
	}
	else if (m_nState == 2 && bChildDone)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
