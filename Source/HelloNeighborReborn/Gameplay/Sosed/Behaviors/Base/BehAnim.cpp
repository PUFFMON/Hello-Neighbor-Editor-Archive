#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehAnim::UBehAnim()
{
	m_strName = TEXT("BehAnim");
}

void UBehAnim::OnStart()
{
	if (m_pAnimation && !m_pAnimation->IsPendingKill())
	{
		m_pSosed->GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
		m_pSosed->GetMesh()->PlayAnimation(m_pAnimation, m_nCount < 0);
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehAnim::OnDestroy()
{
	if (m_bRestore)
	{
		m_pSosed->ResetAnimation();
	}
}

void UBehAnim::OnTick(float DeltaTime)
{
	if (m_pSosed->GetMesh()->GetAnimationMode() != EAnimationMode::AnimationBlueprint)
	{
		if (m_pSosed->GetMesh()->IsPlaying() || m_nCount < 1)
		{
			return;
		}
		// played once more
		if (--m_nCount > 0)
		{
			m_pSosed->GetMesh()->PlayAnimation(m_pAnimation, false);
			return;
		}
	}
	m_eExitCode = SUCCESS_CODE;
}
