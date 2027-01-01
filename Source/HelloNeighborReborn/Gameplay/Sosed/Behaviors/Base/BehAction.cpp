#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAction.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehWaitChange.h"

UBehAction::UBehAction()
{
	m_strName = TEXT("BehAction");
}

UBehAction* UBehAction::FastInit(AFlatActor* pTarget, AMechanic* pMechanic)
{
	m_pTarget = pTarget;
	m_pMechanic = pMechanic;
	check(pTarget->GetActionComponent());
	return this;
}

void UBehAction::OnReturn(EExitCode eExitCode)
{
	switch (m_nState)
	{
	case 2:
		m_eExitCode = SUCCESS_CODE;
		break;
	case 28:
		// the animation played: the action, then the change waited for
		if (m_pMechanic)
		{
			CreateBehavior<UBehWaitChange>(this)->FastInit(m_pMechanic);
			m_nState = 2;
		}
		else if (m_pTarget->GetClass()->IsChildOf<ASwitcher>())
		{
			CreateBehavior<UBehWaitChange>(this)->FastInit(m_pTarget);
			m_nState = 2;
		}
		else
		{
			m_eExitCode = SUCCESS_CODE;
		}
		m_pTarget->GetActionComponent()->MakeAction(m_pSosed, NULL);
		break;
	}
}

void UBehAction::OnStart()
{
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.OpenDoor;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = true;
	m_nState = 28;
}
