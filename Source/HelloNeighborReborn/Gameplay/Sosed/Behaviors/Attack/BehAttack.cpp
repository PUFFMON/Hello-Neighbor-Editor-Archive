// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehAttack.h"
#include "Framework/Util.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehIntercept.h"
#include "Gameplay/Sosed/Behaviors/Base/BehLookAround.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckBed.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehCheckCupboard.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"

UBehAttack::UBehAttack()
{
	alwaysVisibling = false;
	m_srDebugName = TEXT("BehAttack");
	m_eClassType = EBehaviorClassType::BEH_ATTACK;
	UpdateAlways();
}

UBehAttack* UBehAttack::FastInit(bool _alwaysVisibling)
{
	alwaysVisibling = _alwaysVisibling;
	return this;
}

EBehaviorMode UBehAttack::GetSelfMode()
{
	return EBehaviorMode::BM_Attack;
}

void UBehAttack::OnStart()
{
	m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
	m_eState = EBehaviorState::BS_AFRAID;
	m_pSosed->RotationToPoint(m_pHuman->GetActorLocation());
	CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.Afraid, 1, false);
	DelegateHandleVisible = m_pSosed->OnVisibleHuman.AddUObject(this, &UBehAttack::OnVisibleHuman);
	DelegateHandleLose = m_pSosed->OnLoseHuman.AddUObject(this, &UBehAttack::OnLoseHuman);
}

void UBehAttack::OnTick(float DeltaTime)
{
}

bool UBehAttack::InTrap(ATrap* pTrap)
{
	InsertBehavior<UBehAnim>(this, this)->FastInit(pTrap->AnimInTrap, 1, false);
	m_eState = EBehaviorState::BS_IN_TRAP;
	return true;
}

/** Runs straight at the player when there is a free way, else walks. */
void UBehAttack::Hunting()
{
	const TArray<UBehavior*>& Behaviors = m_pSosed->GetBehaviors();
	if (m_pSosed->IsTraceCapsuleToHuman())
	{
		if (Behaviors.Num() < 2 || Behaviors[1]->GetClassType() != EBehaviorClassType::BEH_INTERCEPT)
		{
			InsertBehavior<UBehIntercept>(this, this);
		}
		return;
	}
	if (Behaviors.Num() >= 2)
	{
		switch (Behaviors[1]->GetClassType())
		{
		case EBehaviorClassType::BEH_MOVE:
			((UBehMove*)Behaviors[1])->Initialize(m_pHuman);
			return;
		case EBehaviorClassType::BEH_CHECK_BED:
		case EBehaviorClassType::BEH_CHECK_CUPBOARD:
			return;
		default:
			break;
		}
	}
	InsertBehavior<UBehMove>(this, this)->FastInit2(m_pHuman, 360.0f);
}

void UBehAttack::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	const bool bSee = alwaysVisibling || m_pSosed->IsVisibleHuman();
	const EHumanState eHumanState = m_pHuman->GetState();
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE:
		if (!bSee)
		{
			CreateBehavior<UBehLookAround>(this);
			m_eState = EBehaviorState::BS_LOOKAROUND;
			return;
		}
		CreateBehavior<UBehMove>(this)->FastInit2(m_pHuman, 360.0f);
		m_eState = EBehaviorState::BS_MOVE_VISIB;
		break;
	case EBehaviorState::BS_AFRAID:
		m_pSosed->ResetAnims();
		Hunting();
		m_eState = EBehaviorState::BS_MOVE_VISIB;
		break;
	case EBehaviorState::BS_MOVE_VISIB:
	{
		if (!bSee)
		{
			CreateBehavior<UBehMove>(this)->FastInit(m_pSosed->GetLastTransformHuman().GetLocation(), 360.0f);
			m_eState = EBehaviorState::BS_MOVE;
			return;
		}
		if (eHumanState == EHumanState::ES_CUPBOARD || eHumanState == EHumanState::ES_UNDERBED)
		{
			return;
		}
		const FVector vDelta = m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation();
		if (vDelta.Size2D() >= 200.0f || vDelta.Z <= 100.0f)
		{
			Hunting();
			return;
		}
		m_eState = EBehaviorState::BS_JUMP;
		m_pSosed->Jump();
		m_pSosed->AddMovementInput(vDelta.GetSafeNormal(), 1.0f, false);
		break;
	}
	case EBehaviorState::BS_LOOKAROUND:
		if (!bSee)
		{
			Finish(EBehaviorExitCode::CODE_OK);
			m_pSosed->SetState(ENeighborState::NS_HUNT);
			InsertBehavior<UBehHunt>(nullptr, nullptr);
			const FVector vHuman = m_pSosed->GetLastTransformHuman().GetLocation();
			if (FVector::Dist(vHuman, m_pSosed->GetActorLocation()) > 50.0f)
			{
				break;
			}
			// The player got away here: check the nearest door and the hiding places around.
			ADoor* pNearest = nullptr;
			float fMinDistance = MAX_FLT;
			for (TObjectIterator<ADoor> it; it; ++it)
			{
				if (it->IsActorInitialized() && it->HasActorBegunPlay())
				{
					const FVector vDoor = vHuman - it->GetActorLocation();
					const float fDistance = vDoor.Size();
					if (fDistance < fMinDistance && FMath::Abs(vDoor.Z) < 100.0f)
					{
						m_pSosed->RotationToPoint(it->GetActorLocation());
						if (fDistance < 1000.0f || m_pSosed->IsVisibleActor(*it))
						{
							pNearest = *it;
							fMinDistance = fDistance;
						}
					}
				}
			}
			if (pNearest)
			{
				FScanResult DoorResult;
				DoorResult.m_eType = FScanResult::DOOR;
				DoorResult.m_fValue = 0.0f;
				DoorResult.m_pObject = pNearest;
				UNeighborTask* pDoorTask = new UNeighborTask(DoorResult);
				pDoorTask->m_bResetPatrul = true;
				m_pSosed->InsertTask(EGroupTask::GROUP_DOORS, pDoorTask);
				FScanResult HumanResult;
				HumanResult.m_vPos = vHuman;
				UNeighborTask* pCameraTask = new UNeighborTask(HumanResult);
				pCameraTask->m_eStatus = UNeighborTask::STATUS_SETCAMERA;
				pCameraTask->m_bResetPatrul = true;
				m_pSosed->InsertTask(EGroupTask::GROUP_BUG_ATTACK_SEARCH, pCameraTask);
			}
			bool bHidingPlace = false;
			TArray<FOverlapResult> Overlaps;
			m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, vHuman, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeBox(FVector(400.0f, 400.0f, 100.0f)));
			for (int32 i = 0; i < Overlaps.Num(); ++i)
			{
				AFlatActor* pFlat = Cast<AFlatActor>(Overlaps[i].GetActor());
				if (!pFlat || (!pFlat->IsA<ABed>() && !pFlat->IsA<ACupboard>()))
				{
					continue;
				}
				FHitResult Hit;
				FCollisionQueryParams Params;
				Params.AddIgnoredActor(m_pSosed);
				Params.AddIgnoredActor(m_pHuman);
				Params.AddIgnoredActor(pFlat);
				if (!GetWorld()->LineTraceSingleByChannel(Hit, vHuman, pFlat->GetActorLocation(), ECC_PhysicsBody, Params) && !m_pSosed->IsDublicateObject(pFlat))
				{
					FScanResult Result;
					Result.m_pObject = pFlat;
					UNeighborTask* pTask = new UNeighborTask(Result);
					pTask->m_bResetPatrul = true;
					m_pSosed->InsertTask(EGroupTask::GROUP_BUG_ATTACK_SEARCH, pTask);
					bHidingPlace = true;
				}
			}
			TArray<UNeighborTask*>& Sounds = m_pSosed->GetDeferredTasks(EGroupTask::GROUP_SOUND_FLYOBJECT);
			if (bHidingPlace && Sounds.Num() != 0)
			{
				m_pSosed->AddTask(EGroupTask::GROUP_BUG_ATTACK_SEARCH, Sounds[0]);
				Sounds.Empty();
			}
		}
		break;
	case EBehaviorState::BS_CHECK:
		if (!bSee)
		{
			Finish(EBehaviorExitCode::CODE_OK);
			return;
		}
		CreateBehavior<UBehMove>(this)->FastInit2(m_pHuman, 360.0f);
		m_eState = EBehaviorState::BS_MOVE_VISIB;
		break;
	case EBehaviorState::BS_IN_TRAP:
		m_pSosed->Jump();
		SetSosedSpeed(m_pSosed->m_eAttackSpeed);
		m_pSosed->ResetAnims();
		// falls through
	case EBehaviorState::BS_MOVE_NOVISIB:
		if (!bSee)
		{
			CreateBehavior<UBehMove>(this)->FastInit(m_pSosed->GetLastTransformHuman().GetLocation(), 360.0f);
			m_eState = EBehaviorState::BS_MOVE;
			m_pSosed->SetHeadSeeObject(nullptr);
			return;
		}
		CreateBehavior<UBehMove>(this)->FastInit2(m_pHuman, 360.0f);
		m_eState = EBehaviorState::BS_MOVE_VISIB;
		break;
	default:
		break;
	}
}

void UBehAttack::OnVisibleHuman(AHuman* pHuman)
{
	const EHumanState eHumanState = pHuman->GetState();
	switch (m_eState)
	{
	case EBehaviorState::BS_AFRAID:
	case EBehaviorState::BS_IN_TRAP:
		break;
	case EBehaviorState::BS_MOVE_VISIB:
		if (eHumanState != EHumanState::ES_CUPBOARD && eHumanState != EHumanState::ES_UNDERBED)
		{
			const TArray<UBehavior*>& Behaviors = m_pSosed->GetBehaviors();
			if (Behaviors.Num() > 1)
			{
				if (Behaviors[0]->GetClassType() == EBehaviorClassType::BEH_ATTACK && Behaviors[1]->GetClassType() == EBehaviorClassType::BEH_MOVE && m_pSosed->IsTraceCapsuleToHuman())
				{
					m_pSosed->DestroyBehaviorTo(this);
				}
			}
			else if (Behaviors.Num() == 1)
			{
				Hunting();
			}
		}
		break;
	default:
		Hunting();
		m_eState = EBehaviorState::BS_MOVE_VISIB;
		break;
	}
	m_pSosed->SetHeadSeeObject(m_pHuman);
	if (m_pSosed->CanThrowGlue() && m_pSosed->IsVisibleHuman())
	{
		m_pSosed->ThrowGlue(pHuman);
	}
}

void UBehAttack::OnLoseHuman()
{
	if (m_eState != EBehaviorState::BS_AFRAID && m_eState != EBehaviorState::BS_IN_TRAP)
	{
		Hunting();
		m_eState = EBehaviorState::BS_MOVE_VISIB;
	}
}

bool UBehAttack::OnHide(AFlatActor* pObject)
{
	if (alwaysVisibling || m_pSosed->IsVisibleHuman())
	{
		if (ABed* pBed = Cast<ABed>(pObject))
		{
			InsertBehavior<UBehCheckBed>(this, this)->Initialize(pBed);
		}
		else if (ACupboard* pCupboard = Cast<ACupboard>(pObject))
		{
			InsertBehavior<UBehCheckCupboard>(this, this)->Initialize(pCupboard);
		}
	}
	return true;
}

/** Something was thrown in the neighbor's face. */
bool UBehAttack::OnCollide(AFlatActor* pObject)
{
	if (m_pSosed->GetBlindState() != E_BLIND::EB_UPPED)
	{
		m_pSosed->SetBlindState(E_BLIND::EB_UPPING);
	}
	m_pSosed->SetSpeed(m_pSosed->m_eIdleSpeed);
	return true;
}

void UBehAttack::OnDestroy()
{
	if (m_pSosed)
	{
		m_pSosed->SetBlind(0.0f);
		m_pSosed->OnVisibleHuman.Remove(DelegateHandleVisible);
		m_pSosed->OnLoseHuman.Remove(DelegateHandleLose);
		m_pSosed->SetHeadSeeObject(nullptr);
	}
}
