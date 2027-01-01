// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Human/Human.h"

UBehAnim::UBehAnim()
{
	m_fTimerHover = 60.0f;
	SetDebugName(TEXT("BehAnim"));
}

void UBehAnim::FastInit(UAnimationAsset* pAnimation, int32 nCount, bool bDiscardState)
{
	m_pAnimation = pAnimation;
	count = nCount;
	discardState = bDiscardState;
}

void UBehAnim::OnStart()
{
	if (!m_pAnimation || m_pAnimation->IsPendingKill())
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
		return;
	}
	m_pSosed->GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	m_pSosed->GetMesh()->PlayAnimation(m_pAnimation, count < 0);
	const float fLength = m_pAnimation->GetMaxCurrentTime();
	m_fTimerHover = count > 0 ? count * fLength + 2.0f : 180.0f;
}

void UBehAnim::OnTick(float DeltaTime)
{
	m_fTimerHover -= DeltaTime;
	if (m_pSosed->GetMesh()->GetAnimationMode() == EAnimationMode::AnimationBlueprint)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else if (!m_pSosed->GetMesh()->IsPlaying() && count > 0)
	{
		--count;
		if (count > 0)
		{
			m_pSosed->GetMesh()->PlayAnimation(m_pAnimation, false);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
	}
	if (m_fTimerHover < 0.0f)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

void UBehAnim::OnDestroy()
{
	if (discardState)
	{
		m_pSosed->ResetAnims();
	}
}
