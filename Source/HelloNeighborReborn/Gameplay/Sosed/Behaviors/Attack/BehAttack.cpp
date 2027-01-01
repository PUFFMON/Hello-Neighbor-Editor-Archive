#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehAttack.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Gameplay/Sosed/Behaviors/BehCheck.h"
#include "Gameplay/Sosed/Behaviors/BehIntercept.h"
#include "Gameplay/Sosed/Behaviors/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"

UBehAttack::UBehAttack()
{
	m_strName = TEXT("BehAttack");
	m_eClassType = BEH_ATTACK;
	m_bAlwaysSee = false;
	m_bTickAlways = false;
}

EBehaviorMode UBehAttack::GetSosedMode()
{
	return EBehaviorMode::BM_Attack;
}

bool UBehAttack::InTrap(ATrap* pTrap)
{
	UBehAnim* pAnim = InsertBehavior<UBehAnim>(this, this);
	pAnim->m_pAnimation = pTrap->AnimInTrap;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_nState = 43;
	return true;
}

void UBehAttack::OnDestroy()
{
	m_pSosed->OnSeeHuman.Remove(m_hSeeHuman);
	m_pSosed->OnLostHuman.Remove(m_hLostHuman);
}

void UBehAttack::OnStart()
{
	m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
	m_nState = 30;
	m_pSosed->RotateTo(m_pHuman->GetActorLocation());
	if (GetWorld()->GetNetMode() != NM_Standalone && GetWorld()->GetTimeSeconds() - m_pSosed->m_dAfraidTime < 10.0)
	{
		m_hSeeHuman = m_pSosed->OnSeeHuman.AddUObject(this, &UBehAttack::OnVisibleHuman);
		GoToHuman();
		return;
	}
	m_pSosed->m_dAfraidTime = GetWorld()->GetTimeSeconds();
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.Afraid;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_hSeeHuman = m_pSosed->OnSeeHuman.AddUObject(this, &UBehAttack::OnVisibleHuman);
}

void UBehAttack::GoToHuman()
{
	if (!m_pSosed->IsTargetReachable())
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pHuman;
		pMove->m_fYaw = 360.0f;
	}
	else
	{
		CreateBehavior<UBehIntercept>(this);
	}
	m_nState = 31;
}

void UBehAttack::OnTick(float DeltaTime)
{
	const bool bSee = m_bAlwaysSee || m_pSosed->m_bVisibleHuman;
	const int32 nHide = m_pHuman->GetState();
	if (m_nState == 31)
	{
		if (!bSee)
		{
			m_nState = 32;
			return;
		}
		if (nHide != 2 && nHide != 3)
		{
			if (!m_pSosed->IsTargetReachable())
			{
				UBehMove* pMove = CreateBehavior<UBehMove>(this);
				pMove->m_pTarget = m_pHuman;
				pMove->m_fYaw = 360.0f;
			}
			else
			{
				CreateBehavior<UBehIntercept>(this);
			}
			return;
		}
	}
	else if (m_nState == 32)
	{
		if (!bSee)
		{
			CreateBehavior<UBehLookAround>(this);
			m_nState = 33;
			return;
		}
	}
	else if (m_nState == 33)
	{
		if (!bSee)
		{
			return;
		}
	}
	else
	{
		return;
	}
	if (nHide == 2 || nHide == 3)
	{
		UBehCheck* pCheck = CreateBehavior<UBehCheck>(this);
		pCheck->FastCheck(nHide == 2 ? static_cast<AFlatActor*>(m_pHuman->GetCupboard()) : m_pHuman->GetHidePlace(), NULL);
		m_nState = 35;
		return;
	}
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_pTarget = m_pHuman;
	pMove->m_fYaw = 360.0f;
	m_nState = 31;
}

void UBehAttack::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	const bool bSee = m_bAlwaysSee || m_pSosed->m_bVisibleHuman;
	switch (m_nState)
	{
	case 4:
		if (!bSee)
		{
			CreateBehavior<UBehLookAround>(this);
			m_nState = 33;
			return;
		}
		break;
	case 30:
		m_pSosed->GetController()->StopMovement();
		GoToHuman();

		return;
	case 31:
		if (!bSee || (m_pHuman->GetState() != 2 && m_pHuman->GetState() != 3))
		{
			if (bSee)
			{
				GoToHuman();
			}
			else
			{
				UBehMove* pMove = CreateBehavior<UBehMove>(this);
				pMove->m_vLocation = m_pSosed->m_HumanTransform.GetLocation();
				pMove->m_fYaw = 360.0f;
				m_nState = 4;
			}
		}
		return;
	case 33:
		if (!bSee)
		{
			m_eExitCode = SUCCESS_CODE;
			m_pSosed->SetState(ENeighborState::NS_HUNT);
			InsertBehavior<UBehHunt>(NULL, NULL);
			const FVector vHuman = m_pSosed->m_HumanTransform.GetLocation();
			ADoor* pNearest = NULL;
			float fMinDistance = FLT_MAX;
			for (TGameObjectIterator<ADoor> It; It; ++It)
			{
				if (It->IsActorInitialized() && It->HasActorBegunPlay())
				{
					const FVector vDoor = vHuman - It->GetActorLocation();
					const float fDistance = vDoor.Size();
					if (fDistance < fMinDistance && FMath::Abs(vDoor.Z) < 100.0f)
					{
						m_pSosed->RotateTo(It->GetActorLocation());
						if (fDistance < 1000.0f || m_pSosed->ScannerComponent->IsVisibleActor(*It))
						{
							pNearest = *It;
							fMinDistance = fDistance;
						}
					}
				}
			}
			if (pNearest)
			{
				FScanResult DoorResult;
				DoorResult.m_nType = 1;
				DoorResult.m_fLoudness = 0.0f;
				DoorResult.m_pObject = pNearest;
				m_pSosed->m_ScanTasks[4].Insert(FScanTask(DoorResult, 0, true), 0);
				FScanResult HumanResult;
				HumanResult.m_vLocation = vHuman;
				m_pSosed->m_ScanTasks[1].Insert(FScanTask(HumanResult, 1, true), 0);
			}
		}
		return;
	case 35:
		if (!bSee)
		{
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		break;
	case 43:
		m_pSosed->Jump();
		SetSosedSpeed(m_pSosed->m_eAttackSpeed);
		m_pSosed->GetController()->StopMovement();
		m_pSosed->ResetAnimation();
	case 32:
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		if (!bSee)
		{
			pMove->m_vLocation = m_pSosed->m_HumanTransform.GetLocation();
			pMove->m_fYaw = 360.0f;
			m_nState = 4;
			m_pSosed->m_pHeadSeeObject = NULL;
			return;
		}
		pMove->m_pTarget = m_pHuman;
		pMove->m_fYaw = 360.0f;
		m_nState = 31;
		return;
	}
	default:
		return;
	}
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_pTarget = m_pHuman;
	pMove->m_fYaw = 360.0f;
	m_nState = 31;
}

void UBehAttack::OnVisibleHuman(AHuman* pHuman)
{
	const int32 nHide = pHuman->GetState();
	if (m_nState != 30)
	{
		if (m_nState == 31)
		{
			if (nHide != 2 && nHide != 3 && m_pSosed->m_Behaviors.Num() > 1 &&
				m_pSosed->m_Behaviors[0]->GetClassType() == BEH_ATTACK && m_pSosed->m_Behaviors[1]->GetClassType() == BEH_MOVE &&
				m_pSosed->IsTargetReachable())
			{
				m_pSosed->CutBehaviors(this);
			}
		}
		else if (m_nState != 43)
		{
			if (!m_pSosed->IsTargetReachable())
			{
				UBehMove* pMove = InsertBehavior<UBehMove>(this, this);
				pMove->m_pTarget = m_pHuman;
				pMove->m_fYaw = 360.0f;
			}
			else
			{
				InsertBehavior<UBehIntercept>(this, this);
			}
			m_nState = 31;
		}
	}
	m_pSosed->m_pHeadSeeObject = m_pHuman;
}
