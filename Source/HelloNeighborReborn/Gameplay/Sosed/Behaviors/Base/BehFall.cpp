// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehFall.h"
#include "Gameplay/Sosed/Sosed.h"

UBehFall::UBehFall()
{
	SetDebugName(TEXT("BehFall"));
}

void UBehFall::Initialize(UAnimationAsset* pAnimation)
{
	m_pAnimation = pAnimation;
}

void UBehFall::OnStart()
{
	if (!m_pAnimation || m_pAnimation->IsPendingKill())
	{
		m_eExitCode = EBehaviorExitCode::CODE_FAILED;
		return;
	}
	m_pSosed->GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	m_pSosed->GetMesh()->PlayAnimation(m_pAnimation, false);
}

void UBehFall::OnTick(float DeltaTime)
{
	if (m_pSosed->GetMesh()->GetAnimationMode() == EAnimationMode::AnimationBlueprint || !m_pSosed->GetMesh()->IsPlaying())
	{
		m_eExitCode = EBehaviorExitCode::CODE_OK;
	}
}

void UBehFall::Finish(EBehaviorExitCode eExitCode)
{
	// nothing may interrupt a fall
}

void UBehFall::OnDestroy()
{
	if (m_pSosed)
	{
		m_pSosed->ResetAnims();
		m_pSosed->SetFall(false);
		if (m_eExitCode != EBehaviorExitCode::CODE_DESTROY)
		{
			m_pSosed->SetState(ENeighborState::NS_ATTACK);
		}
	}
}
