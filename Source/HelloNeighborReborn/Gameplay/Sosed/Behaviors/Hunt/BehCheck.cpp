// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheck.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Flour.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehTrap.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehRepair.h"
#include "Gameplay/Sosed/Behaviors/Base/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehSetCamera.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckDoor.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckBed.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckCupboard.h"

namespace
{
	/** Distance from a point to the nearest trap that is in play. */
	float DistanceToNearTrap(const FVector& vPoint)
	{
		float fMinLen = MAX_FLT;
		for (TObjectIterator<ATrap> it; it; ++it)
		{
			const ATrap* pActor = *it;
			if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay())
			{
				fMinLen = FMath::Min(FVector::Dist(vPoint, pActor->GetActorLocation()), fMinLen);
			}
		}
		return fMinLen;
	}
}

UBehCheck::UBehCheck()
{
	m_pObject = nullptr;
	m_pWindow = nullptr;
	m_vLocation = FVector::ZeroVector;
	pushHead = false;
	SetDebugName(TEXT("BehCheck"));
}

void UBehCheck::FastInit(const FVector& vLocation)
{
	m_vLocation = vLocation;
}

void UBehCheck::FastInit2(AFlatActor* pObject, const FVector* pLocation)
{
	m_pObject = pObject;
	if (pLocation)
	{
		m_vLocation = *pLocation;
	}
	m_pWindow = Cast<AWindow>(pObject);
	if (m_pWindow)
	{
		m_vLocation = m_pWindow->GetCenter();
	}
}

void UBehCheck::FastInit3(AWindow* pWindow, const FVector& soundLocation)
{
	m_vLocation = soundLocation;
	m_pObject = pWindow;
	m_pWindow = pWindow;
}

void UBehCheck::OnStart()
{
	Super::OnStart();
	pushHead = false;
	if (!m_pObject)
	{
		CreateBehavior<UBehMove>(this)->FastInit(m_vLocation, 360.0f);
		SetState(EBehaviorState::BS_MOVE);
	}
	else if (ADoor* pDoor = Cast<ADoor>(m_pObject))
	{
		CreateBehavior<UBehCheckDoor>(this)->Initialize(pDoor);
		SetState(EBehaviorState::BS_CHECK_DOOR);
	}
	else if (ACupboard* pCupboard = Cast<ACupboard>(m_pObject))
	{
		CreateBehavior<UBehCheckCupboard>(this)->Initialize(pCupboard);
		SetState(EBehaviorState::BS_CHECK_CUPBOARD);
	}
	else if (ABed* pBed = Cast<ABed>(m_pObject))
	{
		CreateBehavior<UBehCheckBed>(this)->Initialize(pBed);
		SetState(EBehaviorState::BS_CHECK_BED);
	}
	else if (m_pWindow)
	{
		UFlatComponent* pFlat = m_pWindow->GetFlatComponent();
		if (m_pWindow->GetGlassesCount() > 0 && pFlat->SosedPoints.Num() == m_pWindow->GetGlassesCount())
		{
			int32 nBest = 0;
			float fBestDistance = MAX_FLT;
			for (int32 i = 0; i < m_pWindow->GetGlassesCount(); ++i)
			{
				const float fDist = FVector::Dist2D(m_vLocation, m_pWindow->GetGlass(i)->Bounds.GetBox().GetCenter());
				if (fDist < fBestDistance)
				{
					fBestDistance = fDist;
					nBest = i;
				}
			}
			CreateBehavior<UBehMove>(this)->FastInit(pFlat->CalcSonLocation(nBest), pFlat->CalcSonRotationYaw(nBest));
		}
		else
		{
			CreateBehavior<UBehMove>(this)->FastInit(m_vLocation, 360.0f);
		}
		SetState(EBehaviorState::BS_MOVE);
	}
	else
	{
		UBehMove* pBeh = CreateBehavior<UBehMove>(this);
		if (m_vLocation.IsZero())
		{
			pBeh->FastInit2(m_pObject, 360.0f);
		}
		else
		{
			pBeh->FastInit(m_vLocation, 360.0f);
		}
		SetState(EBehaviorState::BS_MOVE);
	}
}

void UBehCheck::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE:
		if (eExitCode != EBehaviorExitCode::CODE_OK)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		else if (m_pWindow)
		{
			m_pSosed->SetActorRotationYaw(m_pWindow->GetActorRotation().Yaw - 90.0f);
			CreateBehavior<UBehAnim>(this)->FastInit(m_pWindow->AnimCheck, 1, true);
			SetState(EBehaviorState::BS_CHECK_WINDOW);
		}
		else if (AFlour* pFlour = Cast<AFlour>(m_pObject))
		{
			CreateBehavior<UBehMove>(this)->FastInit(pFlour->GetPosLastFootPrint(), 360.0f);
			m_pObject = nullptr;
		}
		else if (m_pObject != m_pSosed->m_pGeneralGenerator)
		{
			CreateBehavior<UBehLookAround>(this);
			SetState(EBehaviorState::BS_CHECK_LOCATION);
		}
		else
		{
			ATumbler* pTumbler = Cast<ATumbler>(m_pObject);
			if (pTumbler && pTumbler->GetTumblerState() == ETumblerState::TUMBLER_OFF)
			{
				m_pSosed->RotationToPoint(m_pObject->GetActorLocation());
				pTumbler->NeighborChangeTumblerState();
			}
			Finish(EBehaviorExitCode::CODE_OK);
		}
		break;

	case EBehaviorState::BS_CHECK_LOCATION:
		if (ATrap* pTrap = Cast<ATrap>(m_pObject))
		{
			const ETrapState eTrapState = pTrap->GetTrapState();
			if ((eTrapState == ETrapState::TS_CLOSE || eTrapState == ETrapState::TS_GRAB)
				&& FVector::Dist(pTrap->GetActorLocation(), pTrap->GetChargePos()) < 200.0f
				&& Cast<ASosed>(pTrap->GetChargeCharacter()))
			{
				CreateBehavior<UBehTrap>(this)->Init(pTrap);
				SetState(EBehaviorState::BS_SETTRAP);
				return;
			}
		}
		else if (AVideoCamera* pCamera = Cast<AVideoCamera>(m_pObject))
		{
			if (pCamera->IsBroken() && !pCamera->IsGrab())
			{
				pCamera->SetBroken(false);
				pCamera->SetObservationPoint(pCamera->GetObservationPoint());
				pCamera->OnChangeCamera();
			}
		}
		else if (ATV* pTV = Cast<ATV>(m_pObject))
		{
			if (pTV->GetTumblerState() == ETumblerState::TUMBLER_ON)
			{
				CreateBehavior<UBehRepair>(this)->Initialize(pTV);
				SetState(EBehaviorState::BS_END);
			}
		}
		else if (ATumbler* pTumbler = Cast<ATumbler>(m_pObject))
		{
			if (pTumbler->IsChangeState())
			{
				m_pSosed->RotationToPoint(pTumbler->GetActorLocation());
				pTumbler->NeighborChangeTumblerState();
			}
		}
		Finish(EBehaviorExitCode::CODE_OK);
		break;

	case EBehaviorState::BS_CHECK_WINDOW:
	{
		if (m_pWindow->GetCountChanges() >= 4)
		{
			if (!m_pWindow->bBoarded)
			{
				m_pWindow->SetBoarded(true);
			}
			Finish(EBehaviorExitCode::CODE_OK);
			return;
		}
		FRotator Rotation = m_pWindow->GetActorRotation();
		Rotation.Yaw += 90.0f;
		FVector vNavPos;
		if (!m_pSosed->ProjectPointToNavigation(m_vLocation + Rotation.Vector() * 100.0f, vNavPos))
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		else if (DistanceToNearTrap(vNavPos) > 80.0f)
		{
			CreateBehavior<UBehTrap>(this)->Init(vNavPos);
			SetState(EBehaviorState::BS_SETTRAP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
		break;
	}

	case EBehaviorState::BS_CHECK_HIDE:
		if (m_pHuman && m_pHuman->GetState() == EHumanState::ES_UNDERBED && m_pHuman->GetUnderBed() == m_pObject)
		{
			m_pHuman->Die(m_pSosed->GetMesh()->GetBoneLocation(TEXT("FC_eye_R")));
			CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.BedLookTake, 1, false);
			SetState(EBehaviorState::BS_ENDLESS_WAIT);
		}
		else
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.BedLook, 1, false);
			SetState(EBehaviorState::BS_LAST_ACTION);
		}
		break;

	case EBehaviorState::BS_CHECK_DOOR:
	{
		ADoor* pDoor = Cast<ADoor>(m_pObject);
		if (!pDoor)
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
		else if (FMath::RandRange(0, 1) == 1)
		{
			const FVector vDoorPos = pDoor->GetActorLocation();
			const FVector vDir = (m_pSosed->GetActorLocation() - vDoorPos).GetSafeNormal();
			CreateBehavior<UBehSetCamera>(this)->Initialize(vDoorPos + vDir * 100.0f);
			SetState(EBehaviorState::BS_SETTRAP);
		}
		else if (DistanceToNearTrap(pDoor->GetPosTrapPoint()) > 80.0f)
		{
			CreateBehavior<UBehTrap>(this)->Init(pDoor->GetPosTrapPoint());
			SetState(EBehaviorState::BS_SETTRAP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_OK);
		}
		break;
	}

	case EBehaviorState::BS_END:
	case EBehaviorState::BS_CHECK_CUPBOARD:
	case EBehaviorState::BS_CHECK_BED:
	case EBehaviorState::BS_SETTRAP:
		Finish(EBehaviorExitCode::CODE_OK);
		break;

	default:
		break;
	}
}

void UBehCheck::OnDestroy()
{
	m_pSosed->ResetAnims();
}
