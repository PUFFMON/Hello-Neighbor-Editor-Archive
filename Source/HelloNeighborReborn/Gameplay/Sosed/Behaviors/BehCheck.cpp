#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehCheck.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Flour.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Behaviors/BehCheckCupboard.h"
#include "Gameplay/Sosed/Behaviors/BehCheckDoor.h"
#include "Gameplay/Sosed/Behaviors/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/BehRepair.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehSetCamera.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehTrap.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehCheck::UBehCheck()
	: m_pTarget(NULL)
	, m_vLocation(FVector::ZeroVector)
{
	m_strName = TEXT("BehCheck");
}

void UBehCheck::FastCheck(AFlatActor* pTarget, const FVector* pLocation)
{
	m_pTarget = pTarget;
	if (pLocation)
	{
		m_vLocation = *pLocation;
	}
	m_pWindow = Cast<AWindow>(pTarget);
	if (m_pWindow)
	{
		m_vLocation = m_pWindow->GetCenter();
	}
}

void UBehCheck::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

// A door: checked (UBehCheckDoor, 43). A cupboard: checked (UBehCheckCupboard; the original build then sets state 4 over
// the 41 it set for it). A window whose glasses all have their Neighbor points: to the point of the glass nearest to the
// place (2D). Else to the place, or to the target when there is no place.
void UBehCheck::OnStart()
{
	m_bFound = false;
	if (m_pTarget)
	{
		if (ADoor* pDoor = Cast<ADoor>(m_pTarget))
		{
			CreateBehavior<UBehCheckDoor>(this)->m_pDoor = pDoor;
			m_nState = 43;
			return;
		}
		if (ACupboard* pCupboard = Cast<ACupboard>(m_pTarget))
		{
			CreateBehavior<UBehCheckCupboard>(this)->m_pCupboard = pCupboard;
			m_nState = 41;
			m_nState = 4;
			return;
		}
		if (!m_pWindow)
		{
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			if (m_vLocation.IsZero())
			{
				pMove->m_pTarget = m_pTarget;
				pMove->m_fYaw = 360.0f;
			}
			else
			{
				pMove->m_vLocation = m_vLocation;
				pMove->m_fYaw = 360.0f;
			}
			m_nState = 4;
			return;
		}
		if (m_pWindow->GetFlatComponent()->SosedPoints.Num() == m_pWindow->GetGlassesCount() && m_pWindow->GetFlatComponent()->SosedPoints.Num() > 0)
		{
			int32 nNearest = -1;
			float fMinDistance = 0.0f;
			for (int32 i = 0; i < m_pWindow->GetGlassesCount(); i++)
			{
				float fDistance = (m_vLocation - m_pWindow->GetGlass(i)->Bounds.GetBox().GetCenter()).Size2D();
				if (nNearest < 0 || fDistance < fMinDistance)
				{
					fMinDistance = fDistance;
					nNearest = i;
				}
			}
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_fYaw = m_pWindow->FlatComponent->CalcTargetYaw(nNearest);
			pMove->m_vLocation = m_pWindow->FlatComponent->CalcTargetLocation(nNearest);
			m_nState = 4;
			return;
		}
	}
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_vLocation = m_vLocation;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

// States:
//    4 there (a failed walk: failed): a window: turned along it, the check animation (40); an object with a hiding place
//      for the player (a bed): the look under it (42); flour: on to the last point of its trail, the target forgotten
//      (4 again); else a look around (39)
//   39 looked around: a trap that went off: set again (UBehTrap, 48); a video camera broken by the player and still
//      hanging: put back (AVideoCamera::SetPoint); a TV on: switched off (UBehRepair, 24; done at once); a switch changed:
//      toggled back; done
//   40 the window checked: heard fewer than 4 times: a trap 100 in front of it (failed when that is off the
//      navigation) unless there is one within 80; heard more: boarded up; done
//   42 looked under the bed: the player hiding there: caught (the take animation, 46), else the look animation (45)
//   43 the door checked: half the time a camera 100 out of it on his side, else a trap in the doorway unless there is
//      one within 80; done
//   24, 41, 48 done
//   45, 46 (no step: he stays until interrupted)
void UBehCheck::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 4:
	{
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		if (m_pWindow)
		{
			m_pSosed->SetAngle(m_pWindow->GetActorRotation().Yaw - 90.0f);
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pWindow->AnimCheck;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
			m_nState = 40;
			return;
		}
		if (m_pTarget && m_pTarget->GetHideHumanComponent())
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.BedLookStart;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 42;
			return;
		}
		if (AFlour* pFlour = Cast<AFlour>(m_pTarget))
		{
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_vLocation = pFlour->GetLastPoint();
			pMove->m_fYaw = 360.0f;
			m_pTarget = NULL;
			return;
		}
		CreateBehavior<UBehLookAround>(this);
		m_nState = 39;
		return;
	}
	default:
		return;
	case 24:
	case 41:
	case 48:
		break;
	case 39:
	{
		ATrap* pTrap = Cast<ATrap>(m_pTarget);
		if (pTrap && pTrap->GetTrapState() == TS_CLOSE)
		{
			CreateBehavior<UBehTrap>(this)->m_pTrap = pTrap;
			m_nState = 48;
			return;
		}
		if (AVideoCamera* pCamera = Cast<AVideoCamera>(m_pTarget))
		{
			if (pCamera->m_bBroken && !pCamera->m_bTaken)
			{
				pCamera->SetPoint(pCamera->m_vPoint);
			}
		}
		else if (ATV* pTV = Cast<ATV>(m_pTarget))
		{
			if (pTV->GetTumblerState() == ETumblerState::TUMBLER_ON)
			{
				CreateBehavior<UBehRepair>(this)->m_pTV = pTV;
				m_nState = 24;
			}
		}
		else
		{
			ATumbler* pTumbler = Cast<ATumbler>(m_pTarget);
			if (pTumbler && pTumbler->m_nChangeStates != 0)
			{
				m_pSosed->RotateTo(pTumbler->GetActorLocation());
				pTumbler->NeighborToggle();
			}
		}
		break;
	}
	case 40:
		if (m_pWindow->m_nHeardCount < 4)
		{
			FRotator Rotation = m_pWindow->GetActorRotation();
			Rotation.Yaw += 90.0f;
			FVector vLocation;
			if (m_pSosed->ProjectPoint(m_vLocation + Rotation.Vector() * 100.0f, vLocation))
			{
				float fMinDistance = FLT_MAX;
				for (TGameObjectIterator<ATrap> It; It; ++It)
				{
					if (It->IsActorInitialized())
					{
						fMinDistance = FMath::Min(fMinDistance, (vLocation - It->GetActorLocation()).Size());
					}
				}
				if (fMinDistance > 80.0f)
				{
					CreateBehavior<UBehTrap>(this)->m_vLocation = vLocation;
					m_nState = 48;
					return;
				}
				break;
			}
			m_eExitCode = FAILED_CODE;
			return;
		}
		if (!m_pWindow->bBoarded)
		{
			m_pWindow->SetBoarded(true);
		}
		break;
	case 42:
	{
		if (m_pHuman && m_pHuman->GetState() == 3 && m_pHuman->GetHidePlace() == m_pTarget)
		{
			m_pHuman->Die(m_pSosed->GetMesh()->GetBoneLocation(FName(TEXT("FC_eye_R"))));
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.BedLookTake;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 46;
			return;
		}
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.BedLook;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_nState = 45;
		return;
	}
	case 43:
		if (ADoor* pDoor = Cast<ADoor>(m_pTarget))
		{
			if (FMath::RandHelper(2) == 1)
			{
				UBehSetCamera* pSetCamera = CreateBehavior<UBehSetCamera>(this);
				FVector vDirection = m_pSosed->GetActorLocation() - pDoor->GetActorLocation();
				vDirection.Normalize();
				pSetCamera->m_vLocation = pDoor->GetActorLocation() + vDirection * 100.0f;
				m_nState = 48;
				return;
			}
			FVector vLocation;
			if (m_pSosed->ProjectPoint(pDoor->GetActorLocation(), vLocation))
			{
				float fMinDistance = FLT_MAX;
				for (TGameObjectIterator<ATrap> It; It; ++It)
				{
					if (It->IsActorInitialized())
					{
						fMinDistance = FMath::Min(fMinDistance, (vLocation - It->GetActorLocation()).Size());
					}
				}
				if (fMinDistance > 80.0f)
				{
					CreateBehavior<UBehTrap>(this)->m_vLocation = vLocation;
					m_nState = 48;
					return;
				}
			}
		}
		break;
	}
	m_eExitCode = SUCCESS_CODE;
}