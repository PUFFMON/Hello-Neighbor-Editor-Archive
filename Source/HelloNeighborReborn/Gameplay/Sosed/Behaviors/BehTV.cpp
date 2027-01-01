#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehTV.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Sosed/Behaviors/BehRestore.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehTV::UBehTV()
	: m_pTV(NULL)
	, m_pBed(NULL)
	, m_pChair(NULL)
	, m_pTumbler(NULL)
	, m_nCount(0)
	, m_fTime(20.0f)
	, m_bMoveChair(false)
	, m_bUnusedF4(false)
{
	m_strName = TEXT("BehTV");
	m_pUnusedD0 = NULL;
	m_nUnusedF0 = 0;
}

// The on/off animation's notify switches the TV
bool UBehTV::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation != m_pTV->AnimOnOff)
	{
		return false;
	}
	if (m_pTV->GetTumblerState() == ETumblerState::TUMBLER_OFF)
	{
		m_pTV->SetTumblerState(ETumblerState::TUMBLER_ON);
		return true;
	}
	m_pTV->SetTumblerState(ETumblerState::TUMBLER_OFF);
	return true;
}

void UBehTV::OnDestroy()
{
	m_pSosed->ResetAnimation();
	m_pSosed->m_pHeadSeeObject = NULL;
	if (m_nState == 17)
	{
		m_pSosed->DoRelease(m_pTV);
	}
	if (m_pChair)
	{
		UPrimitiveComponent* pPrimitive = m_pChair->GetPrimitiveComponent();
		if (!pPrimitive->IsSimulatingPhysics())
		{
			pPrimitive->SetSimulatePhysics(true);
		}
	}
}

void UBehTV::OnStart()
{
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_pTarget = m_pTV;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

void UBehTV::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

// States:
//    4 walking to the TV: turned to it; moved away from its place (10 or more): taken and carried back (17); off:
//      switched on (22); on: a seat (SearchSeat)
//   17 carrying it back: restored (49); failed: dropped
//   49 restored: turned to it; in its place: the on/off animation (22), else failed
//   22 the TV switched: with electricity, a seat (none: failed); else to the tumbler that cuts it (44)
//   44 at the tumbler: turned to it, on again when off; a seat (none: failed)
//   21 at the seat: come to move the chair: it is set where it fits in front of the TV (circles around where it is,
//      radius 0, 50 and 100), facing the TV, a seat again. Else, a chair turned by others: failed; turned the way it
//      faces, the sit down animation (23)
//   23 watching (his head on the TV): the sit animation, every other time a random one, until more than 7 played
//      and the time is up: the stand up animation (2)
//    2 up: back to the TV (25)
//   25 at the TV: turned to it, switched off (24)
//   24 done
// Failed walks fail it.
void UBehTV::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	switch (m_nState)
	{
	case 2:
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pTV;
		pMove->m_fYaw = 360.0f;
		m_nState = 25;
		return;
	}
	case 4:
		if (eExitCode != SUCCESS_CODE)
		{
			break;
		}
		m_pSosed->RotateTo(m_pTV->GetActorLocation());
		if ((m_pTV->m_StartTransform.GetLocation() - m_pTV->GetActorLocation()).Size() >= 10.0f)
		{
			m_pSosed->TakeObject(ESosedSocket::SS_Hand, m_pTV);
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_vLocation = m_pTV->m_StartTransform.GetLocation();
			pMove->m_fYaw = 360.0f;
			m_nState = 17;
			return;
		}
		if (m_pTV->GetTumblerState() == ETumblerState::TUMBLER_OFF)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pTV->AnimOnOff;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
			m_nState = 22;
			return;
		}
		if (SearchSeat())
		{
			return;
		}
		break;
	case 17:
		if (eExitCode == SUCCESS_CODE)
		{
			CreateBehavior<UBehRestore>(this)->m_pObject = m_pTV;
			m_nState = 49;
			return;
		}
		m_eExitCode = FAILED_CODE;
		m_pSosed->DoRelease(m_pTV);
		return;
	case 21:
	{
		if (eExitCode != SUCCESS_CODE)
		{
			break;
		}
		if (m_bMoveChair)
		{
			m_bMoveChair = false;
			const FVector vChair = m_pChair->GetActorLocation();
			m_pSosed->RotateTo(vChair);
			m_pChair->GetPrimitiveComponent()->SetSimulatePhysics(true);
			m_pChair->SetActorRelativeRotation(FRotator::ZeroRotator);
			const FVector vExtent = m_pChair->GetRootComponent()->Bounds.GetBox().GetExtent() * 1.3f;
			FVector vFloor;
			if (!m_pSosed->ProjectPoint(vChair, vFloor))
			{
				break;
			}
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(m_pChair);
			const FCollisionShape Shape = FCollisionShape::MakeBox(vExtent);
			const FVector vTV = m_pTV->GetActorLocation();
			const FVector vTVDirection = m_pTV->GetActorRotation().Vector().GetSafeNormal();
			const float fZ = vExtent.Z * 1.1f + vFloor.Z;
			float fRadius = 0.0f;
			for (int32 i = 0; i < 3; i++)
			{
				float fAngle = 0.0f;
				do
				{
					const FVector vPoint(FMath::Sin(fAngle) * fRadius + vChair.X, FMath::Cos(fAngle) * fRadius + vChair.Y, fZ);
					TArray<FOverlapResult> Overlaps;
					m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, vPoint, FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, Params);
					if (Overlaps.Num() == 0 && (vTV - m_pChair->GetActorLocation()).Size() < 600.0f && ((vPoint - vTV).GetSafeNormal() | vTVDirection) > 0.5f)
					{
						m_pChair->SetActorLocation(vPoint);
						m_rChair = FRotator(0.0f, (vTV - vPoint).GetSafeNormal().ToOrientationRotator().Yaw, 0.0f);
						m_pChair->SetActorRelativeRotation(m_rChair);
						m_pChair->SetNoiseDelay(5.0f);
						if (!SearchSeat())
						{
							m_eExitCode = FAILED_CODE;
						}
						return;
					}
					fAngle += PI / 8;
				} while (fAngle < 2 * PI);
				fRadius += 50.0f;
			}
			m_eExitCode = FAILED_CODE;
			return;
		}
		if (m_pChair && !m_rChair.Equals(m_pChair->GetActorRotation(), 5.0f))
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_nState = 23;
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		if (m_pBed)
		{
			m_pSosed->SetAngle(m_pBed->GetActorRotation().Yaw);
			pAnim->m_pAnimation = m_pBed->AnimSitDown;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
		}
		else if (m_pChair)
		{
			m_pSosed->SetAngle(m_pChair->GetActorRotation().Yaw);
			pAnim->m_pAnimation = m_pChair->AnimSitDown;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
		}
		return;
	}
	case 22:
		if (m_pTV->HasElectricity())
		{
			if (SearchSeat())
			{
				return;
			}
			break;
		}
		m_pTumbler = Cast<ATumbler>(m_pTV->FindBlocked());
		if (m_pTumbler)
		{
			UBehMove* pMove = CreateBehavior<UBehMove>(this);
			pMove->m_pTarget = m_pTumbler;
			pMove->m_fYaw = 360.0f;
			m_nState = 44;
			return;
		}
		break;
	case 23:
	{
		if (m_nCount > 7 && m_fTime < 0.0f)
		{
			m_pSosed->m_pHeadSeeObject = NULL;
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			if (m_pBed)
			{
				pAnim->m_pAnimation = m_pBed->AnimStandUp;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
				m_nState = 2;
				return;
			}
			if (m_pChair)
			{
				pAnim->m_pAnimation = m_pChair->AnimStandUp;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
			}
			m_nState = 2;
			return;
		}
		m_pSosed->m_pHeadSeeObject = m_pTV;
		// the time runs while he watches
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_bTickParent = true;
		if (m_nCount % 2 == 0)
		{
			pAnim->m_pAnimation = m_pTV->AnimSit;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
		}
		else
		{
			switch (FMath::RandHelper(3))
			{
			case 0:
				pAnim->m_pAnimation = m_pTV->AnimRandom1;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
				break;
			case 1:
				pAnim->m_pAnimation = m_pTV->AnimRandom2;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
				break;
			case 2:
				pAnim->m_pAnimation = m_pTV->AnimRandom3;
				pAnim->m_nCount = 1;
				pAnim->m_bRestore = true;
				break;
			}
		}
		m_nCount++;
		return;
	}
	case 24:
		m_eExitCode = SUCCESS_CODE;
		return;
	case 25:
		if (eExitCode == SUCCESS_CODE)
		{
			m_pSosed->RotateTo(m_pTV->GetActorLocation());
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pTV->AnimOnOff;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
			m_nState = 24;
			return;
		}
		break;
	case 44:
		if (eExitCode != SUCCESS_CODE)
		{
			break;
		}
		m_pSosed->RotateTo(m_pTumbler->GetActorLocation());
		if (m_pTumbler->GetTumblerState() == ETumblerState::TUMBLER_OFF)
		{
			m_pTumbler->NeighborToggle();
		}
		if (SearchSeat())
		{
			return;
		}
		break;
	case 49:
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			m_pSosed->DoRelease(m_pTV);
			return;
		}
		m_pSosed->RotateTo(m_pTV->GetActorLocation());
		if ((m_pTV->m_StartTransform.GetLocation() - m_pTV->GetActorLocation()).Size() < 10.0f)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pTV->AnimOnOff;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
			m_nState = 22;
			return;
		}
		break;
	default:
		return;
	}
	m_eExitCode = FAILED_CODE;
}

// The seats: the TV's forward direction F; a seat within 600 of it that faces it (its own forward against F below -0.5)
// and stands in front of it (the direction from the TV to it along F above 0.5). The beds first, then the chairs. Else
// a chair within 600 in front of it: he goes to move it (no physics while he goes).
bool UBehTV::SearchSeat()
{
	FVector vTVLocation = m_pTV->GetActorLocation();
	FVector vTVDirection = m_pTV->GetActorRotation().Vector().GetSafeNormal();
	for (TGameObjectIterator<ABed> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->HasActorBegunPlay() && (vTVLocation - It->GetActorLocation()).Size() < 600.0f)
		{
			FVector vDirection = It->GetActorRotation().Vector().GetSafeNormal();
			FVector vToSeat = (It->GetActorLocation() - vTVLocation).GetSafeNormal();
			if ((vDirection | vTVDirection) < -0.5f && (vToSeat | vTVDirection) > 0.5f)
			{
				m_pBed = *It;
				UBehMove* pMove = CreateBehavior<UBehMove>(this);
				pMove->m_pTarget = m_pBed;
				pMove->m_fYaw = 360.0f;
				m_nState = 21;
				return true;
			}
		}
	}
	for (TGameObjectIterator<AChair> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->HasActorBegunPlay() && (vTVLocation - It->GetActorLocation()).Size() < 600.0f)
		{
			FVector vDirection = It->GetActorRotation().Vector().GetSafeNormal();
			FVector vToSeat = (It->GetActorLocation() - vTVLocation).GetSafeNormal();
			if ((vDirection | vTVDirection) < -0.5f && (vToSeat | vTVDirection) > 0.5f)
			{
				m_pChair = *It;
				m_rChair = m_pChair->GetActorRotation();
				UBehMove* pMove = CreateBehavior<UBehMove>(this);
				pMove->m_pTarget = m_pChair;
				pMove->m_fYaw = 360.0f;
				m_nState = 21;
				return true;
			}
		}
	}
	for (TGameObjectIterator<AChair> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->HasActorBegunPlay() && (vTVLocation - It->GetActorLocation()).Size() < 600.0f)
		{
			FVector vToSeat = (It->GetActorLocation() - vTVLocation).GetSafeNormal();
			if ((vToSeat | vTVDirection) > 0.5f)
			{
				m_pChair = *It;
				UBehMove* pMove = CreateBehavior<UBehMove>(this);
				pMove->m_pTarget = m_pChair;
				pMove->m_fYaw = 360.0f;
				m_pChair->GetPrimitiveComponent()->SetSimulatePhysics(false);
				m_bMoveChair = true;
				m_nState = 21;
				return true;
			}
		}
	}
	return false;
}