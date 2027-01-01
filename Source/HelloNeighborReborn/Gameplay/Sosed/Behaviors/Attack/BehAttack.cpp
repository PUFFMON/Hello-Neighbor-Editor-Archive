#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehAttack.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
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
	m_bTickAlways = true;
}

EBehaviorMode UBehAttack::GetSosedMode()
{
	return EBehaviorMode::BM_Attack;
}

// The in trap animation (interrupting what he does), then a jump out (47)
bool UBehAttack::InTrap(ATrap* pTrap)
{
	UBehAnim* pAnim = InsertBehavior<UBehAnim>(this, this);
	pAnim->m_pAnimation = pTrap->AnimInTrap;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_nState = 47;
	return true;
}

// Blinded (ASosed::Tick counts it down), slowed to his idle speed
bool UBehAttack::OnCrash(AFlatActor* pActor)
{
	if (m_pSosed->m_nBlindState != 2)
	{
		m_pSosed->m_nBlindState = 1;
	}
	m_pSosed->SetSpeed(m_pSosed->m_eIdleSpeed);
	return true;
}

void UBehAttack::OnDestroy()
{
	m_pSosed->m_fBlind = 0.0f;
	m_pSosed->OnSeeHuman.Remove(m_hSeeHuman);
	m_pSosed->OnLostHuman.Remove(m_hLostHuman);
}

void UBehAttack::OnStart()
{
	m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
	m_nState = 33;
	m_pSosed->RotateTo(m_pHuman->GetActorLocation());
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pSosed->Animations.Afraid;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_hSeeHuman = m_pSosed->OnSeeHuman.AddUObject(this, &UBehAttack::OnVisibleHuman);
	m_hLostHuman = m_pSosed->OnLostHuman.AddUObject(this, &UBehAttack::OnLostHuman);
}

void UBehAttack::GoToHuman()
{
	const int32 nBehaviors = m_pSosed->m_Behaviors.Num();
	if (!m_pSosed->IsTargetReachable())
	{
		if (nBehaviors < 2 || m_pSosed->m_Behaviors[1]->GetClassType() != BEH_MOVE)
		{
			UBehMove* pMove = InsertBehavior<UBehMove>(this, this);
			pMove->m_pTarget = m_pHuman;
			pMove->m_fYaw = 360.0f;
		}
		else if (m_pSosed->m_Behaviors[1])
		{
			Cast<UBehMove>(m_pSosed->m_Behaviors[1])->SetTarget(m_pHuman);
		}
	}
	else if (nBehaviors < 2 || m_pSosed->m_Behaviors[1]->GetClassType() != BEH_INTERCEPT)
	{
		InsertBehavior<UBehIntercept>(this, this);
	}
}

// States:
//   33 the afraid animation: after him (34)
//   34 after him (the walk or the cut off ended): lost: to where he was seen last (4); hiding: nothing; above him and
//      close: a jump towards him (55); else after him again
//    4 there: lost: a look around (36); seen: after him (34)
//   36 looked around: lost: done, the Neighbor hunts; he stands where the player was seen last: the door nearest to it
//      (within 100 in height; he turns to each one nearer than the last; one within 1000 or in his sight), a camera
//      there, and the beds and cupboards around it (with nothing in between) first
//   38 a hiding place checked: lost: done; seen: after him (34)
//   47 out of the trap: a jump, his attack speed, the animation blueprint back; then as 35
//   35 lost: to where he was seen last (4), his head free; seen: after him (34)
void UBehAttack::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	bool bSee = m_bAlwaysSee || m_pSosed->m_bVisibleHuman;
	int32 nHideState = m_pHuman->GetState();
	switch (m_nState)
	{
	case 4:
	{
		if (!bSee)
		{
			CreateBehavior<UBehLookAround>(this);
			m_nState = 36;
			return;
		}
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pHuman;
		pMove->m_fYaw = 360.0f;
		m_nState = 34;
		break;
	}
	case 33:
		m_pSosed->ResetAnimation();
		GoToHuman();
		m_nState = 34;
		break;
	case 34:
	{
		if (!bSee)
		{
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_vLocation = m_pSosed->m_HumanTransform.GetLocation();
			pMove->m_fYaw = 360.0f;
			m_nState = 4;
			return;
		}
		if (nHideState == 2 || nHideState == 3)
		{
			return;
		}
		const FVector vDelta = m_pHuman->GetActorLocation() - m_pSosed->GetActorLocation();
		if (vDelta.Size2D() >= 200.0f || vDelta.Z <= 100.0f)
		{
			GoToHuman();
			return;
		}
		m_nState = 55;
		m_pSosed->Jump();
		m_pSosed->AddMovementInput(vDelta.GetSafeNormal(), 1.0f, false);
		break;
	}
	case 36:
		if (!bSee)
		{
			m_eExitCode = SUCCESS_CODE;
			m_pSosed->SetState(ENeighborState::NS_HUNT);
			InsertBehavior<UBehHunt>(NULL, NULL);
			const FVector vHuman = m_pSosed->m_HumanTransform.GetLocation();
			if (FVector::Dist(vHuman, m_pSosed->GetActorLocation()) <= 50.0f)
			{
				ADoor* pNearest = NULL;
				float fMinDistance = FLT_MAX;
				for (TGameObjectIterator<ADoor> It; It; ++It)
				{
					if (It->IsActorInitialized() && It->HasActorBegunPlay())
					{
						FVector vDoor = vHuman - It->GetActorLocation();
						float fDistance = vDoor.Size();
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
				// the hiding places around that place, with nothing in between
				bool bHidingPlace = false;
				// (the original draws this box in red for 4 seconds here; nothing in its Shipping build)
				const FCollisionShape Shape = FCollisionShape::MakeBox(FVector(400.0f, 400.0f, 100.0f));
				TArray<FOverlapResult> Overlaps;
				m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, vHuman, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, Shape);
				for (int32 i = 0; i < Overlaps.Num(); i++)
				{
					AActor* pActor = Overlaps[i].GetActor();
					AFlatActor* pFlat = Cast<AFlatActor>(pActor);
					if (pFlat && (pFlat->IsA<ABed>() || pFlat->IsA<ACupboard>()))
					{
						FHitResult Hit;
						FCollisionQueryParams Params;
						Params.AddIgnoredActor(m_pSosed);
						Params.AddIgnoredActor(m_pHuman);
						Params.AddIgnoredActor(pFlat);
						if (!GetWorld()->LineTraceSingleByChannel(Hit, vHuman, pFlat->GetActorLocation(), ECC_PhysicsBody, Params) && !m_pSosed->HasScanTask(pFlat))
						{
							FScanResult Result;
							Result.m_pObject = pFlat;
							m_pSosed->m_ScanTasks[1].Insert(FScanTask(Result, 0, true), 0);
							bHidingPlace = true;
						}
					}
				}
				// they come before what he hears now
				if (bHidingPlace && m_pSosed->m_ScanTasks[0].Num() != 0)
				{
					m_pSosed->AddScanTaskBack(1, m_pSosed->m_ScanTasks[0][0]);
					m_pSosed->m_ScanTasks[0].Reset();
				}
			}
		}
		break;
	case 38:
	{
		if (!bSee)
		{
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pHuman;
		pMove->m_fYaw = 360.0f;
		m_nState = 34;
		break;
	}
	case 47:
		m_pSosed->Jump();
		SetSosedSpeed(m_pSosed->m_eAttackSpeed);
		m_pSosed->ResetAnimation();
	case 35:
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
		m_nState = 34;
		break;
	}
	}
}

// Seen (the scanner, ASosed::OnSeePawn): his head on the player; glue thrown when it can be. Walking to him (34, not
// hiding) and able to reach him now: the walk interrupted. In any other state but the afraid animation (33) and the
// trap (47): after him at once
void UBehAttack::OnVisibleHuman(AHuman* pHuman)
{
	int32 nHideState = pHuman->GetState();
	if (m_nState != 33)
	{
		if (m_nState == 34)
		{
			if (nHideState != 2 && nHideState != 3)
			{
				const int32 nBehaviors = m_pSosed->m_Behaviors.Num();
				if (nBehaviors < 2)
				{
					if (nBehaviors == 1)
					{
						GoToHuman();
					}
				}
				else if (m_pSosed->m_Behaviors[0]->GetClassType() == BEH_ATTACK && m_pSosed->m_Behaviors[1]->GetClassType() == BEH_MOVE && m_pSosed->IsTargetReachable())
				{
					m_pSosed->CutBehaviors(this);
				}
			}
		}
		else if (m_nState != 47)
		{
			GoToHuman();
			m_nState = 34;
		}
	}
	m_pSosed->m_pHeadSeeObject = m_pHuman;
	if (m_pSosed->CanThrowGlue() && m_pSosed->m_bVisibleHuman)
	{
		m_pSosed->OnThrowGlue(pHuman);
		m_pSosed->m_fThrowGlue = m_pSosed->m_fParamDelayThrowGlue;
	}
}

// Lost: after him still (to where he went)
void UBehAttack::OnLostHuman()
{
	m_pHuman->GetState();
	if (m_nState != 33 && m_nState != 47)
	{
		GoToHuman();
		m_nState = 34;
	}
}
