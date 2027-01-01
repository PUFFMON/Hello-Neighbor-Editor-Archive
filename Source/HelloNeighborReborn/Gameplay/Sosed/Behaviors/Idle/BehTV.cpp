// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehTV.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehRestore.h"

namespace
{
	const float MaxDistanceSitDown = 600.0f;

	/** Is the object close to the screen and in front of it? */
	bool IsInFrontOfTV(const FVector& vPoint, const FVector& vPosTV, const FVector& vDirTV)
	{
		return FVector::Dist(vPoint, vPosTV) < MaxDistanceSitDown
			&& FVector::DotProduct((vPoint - vPosTV).GetSafeNormal(), vDirTV) > 0.5f;
	}
}

UBehTV::UBehTV()
{
	m_pTV = nullptr;
	m_pBed = nullptr;
	m_pChair = nullptr;
	m_pTumbler = nullptr;
	m_nCountSeeTV = 0;
	m_fTimeSee = 20.0f;
	m_SetRotChair = FRotator::ZeroRotator;
	m_bNeedTransformChair = false;
	state = ES_COMMON;
	viewLocation = FVector::ZeroVector;
	viewRotation = FRotator::ZeroRotator;
	pSwitcher = nullptr;
	pSitObject = nullptr;
	timer = 0.0f;
	timeLeft = 0.0f;
	m_bBehaviorFinish = false;
	SetDebugName(TEXT("BehTV"));
}

UBehTV* UBehTV::FastInit(ATV* _pTV, AFlatActor* _pSitdown, float _time)
{
	timeLeft = _time;
	m_pTV = _pTV;
	pSitObject = _pSitdown;
	return this;
}

void UBehTV::Initialize(ATV* pTV, float* pTimeSee)
{
	m_pTV = pTV;
	if (pTimeSee)
	{
		m_fTimeSee = *pTimeSee;
	}
}

void UBehTV::OnStart()
{
	Super::OnStart();
	CreateBehavior<UBehMove>(this)->FastInit2(m_pTV, 360.0f);
	SetState(EBehaviorState::BS_MOVE);
}

void UBehTV::OnTick(float deltaTime)
{
	m_fTimeSee -= deltaTime;
}

bool UBehTV::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation == m_pTV->AnimOnOff)
	{
		m_pTV->SetTumblerState(m_pTV->GetTumblerState() != ETumblerState::TUMBLER_OFF ? ETumblerState::TUMBLER_OFF : ETumblerState::TUMBLER_ON);
		return true;
	}
	return false;
}

void UBehTV::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	const bool bOk = eExitCode == EBehaviorExitCode::CODE_OK;
	const FVector vPosTV = m_pTV->GetActorLocation();
	const FVector vStartTV = m_pTV->GetStartTransform().GetLocation();
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVE:
		if (!bOk)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		m_pSosed->RotationToPoint(vPosTV);
		if (FVector::Dist(vPosTV, vStartTV) < 10.0f)
		{
			if (m_pTV->GetTumblerState() == ETumblerState::TUMBLER_OFF)
			{
				CreateBehavior<UBehAnim>(this)->FastInit(m_pTV->AnimOnOff, 1, true);
				SetState(EBehaviorState::BS_START);
			}
			else if (!SelectPlaceSitDown())
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
			}
		}
		else
		{
			// Somebody moved the TV: bring it back first.
			m_pSosed->TakeObject(ESosedSocket::SS_Hand, m_pTV);
			CreateBehavior<UBehMove>(this)->FastInit(vStartTV, 360.0f);
			SetState(EBehaviorState::BS_TO_STAND);
		}
		break;

	case EBehaviorState::BS_TO_STAND:
		if (bOk)
		{
			CreateBehavior<UBehRestore>(this)->FastInit(m_pTV);
			SetState(EBehaviorState::BS_MOVE_TO_POINT);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			m_pSosed->DropObject(m_pTV);
		}
		break;

	case EBehaviorState::BS_MOVE_TO_POINT:
		if (!bOk)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			m_pSosed->DropObject(m_pTV);
			return;
		}
		m_pSosed->RotationToPoint(vPosTV);
		if (FVector::Dist(vPosTV, vStartTV) < 10.0f)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pTV->AnimOnOff, 1, true);
			SetState(EBehaviorState::BS_START);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;

	case EBehaviorState::BS_START:
		if (m_pTV->HasElectricity())
		{
			if (!SelectPlaceSitDown())
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
			}
			return;
		}
		m_pTumbler = Cast<ATumbler>(m_pTV->GetBreakElectricityObject());
		if (m_pTumbler)
		{
			CreateBehavior<UBehMove>(this)->FastInit2(m_pTumbler, 360.0f);
			SetState(EBehaviorState::BS_CHECK_TUMBLER);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;

	case EBehaviorState::BS_CHECK_TUMBLER:
		if (!bOk)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		m_pSosed->RotationToPoint(m_pTumbler->GetActorLocation());
		if (m_pTumbler->GetTumblerState() == ETumblerState::TUMBLER_OFF)
		{
			m_pTumbler->NeighborChangeTumblerState();
		}
		if (!SelectPlaceSitDown())
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;

	case EBehaviorState::BS_MOVE_OBJECT:
		if (!bOk)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		if (m_bNeedTransformChair)
		{
			// Turn the chair to the TV, on the nearest free place in front of the screen.
			m_bNeedTransformChair = false;
			const FVector vChairPos = m_pChair->GetActorLocation();
			m_pSosed->RotationToPoint(vChairPos);
			m_pChair->GetPrimitiveComponent()->SetSimulatePhysics(true);
			m_pChair->SetActorRelativeRotation(FRotator::ZeroRotator);
			const FVector vExtent = m_pChair->GetRootComponent()->Bounds.BoxExtent * 1.3f;
			FVector vPointFloor;
			if (!m_pSosed->ProjectPointToNavigation(vChairPos, vPointFloor))
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
				return;
			}
			FCollisionQueryParams CollisionParms;
			CollisionParms.AddIgnoredActor(m_pChair);
			const FVector vDirTV = m_pTV->GetActorRotation().Vector().GetSafeNormal();
			float fRadiusFind = 0.0f;
			for (int32 i = 0; i < 3; ++i, fRadiusFind += 50.0f)
			{
				for (float a = 0.0f; a < 2.0f * PI; a += PI / 8.0f)
				{
					const FVector vPoint(vPointFloor.X + FMath::Sin(a) * fRadiusFind, vPointFloor.Y + FMath::Cos(a) * fRadiusFind, vPointFloor.Z + vExtent.Z * 1.1f);
					TArray<FOverlapResult> overlaps;
					m_pSosed->GetWorld()->OverlapMultiByChannel(overlaps, vPoint, FRotator::ZeroRotator.Quaternion(), ECollisionChannel::ECC_PhysicsBody, FCollisionShape::MakeBox(vExtent), CollisionParms);
					if (overlaps.Num() > 0 || !IsInFrontOfTV(vPoint, vPosTV, vDirTV))
					{
						continue;
					}
					m_pChair->SetActorLocation(vPoint);
					m_SetRotChair = FRotator(0.0f, (vPosTV - vPoint).GetSafeNormal().Rotation().Yaw, 0.0f);
					m_pChair->SetActorRelativeRotation(m_SetRotChair);
					m_pChair->SetTimeIgnoreNeighborn(5.0f);
					if (!SelectPlaceSitDown())
					{
						Finish(EBehaviorExitCode::CODE_FAILED);
					}
					return;
				}
			}
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		if (m_pChair && !m_pChair->GetActorRotation().Equals(m_SetRotChair, 5.0f))
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		{
			SetState(EBehaviorState::BS_LOOP);
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			if (m_pBed)
			{
				m_pSosed->SetActorRotationYaw(m_pBed->GetActorRotation().Yaw);
				pBeh->FastInit(m_pBed->AnimSitDown, 1, false);
			}
			else if (m_pChair)
			{
				m_pSosed->SetActorRotationYaw(m_pChair->GetActorRotation().Yaw);
				pBeh->FastInit(m_pChair->AnimSitDown, 1, false);
			}
		}
		break;

	case EBehaviorState::BS_LOOP:
	{
		if (m_nCountSeeTV > 7 && m_fTimeSee < 0.0f)
		{
			m_pSosed->SetHeadSeeObject(nullptr);
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			if (m_pBed)
			{
				pBeh->FastInit(m_pBed->AnimStandUp, 1, true);
			}
			else if (m_pChair)
			{
				pBeh->FastInit(m_pChair->AnimStandUp, 1, true);
			}
			SetState(EBehaviorState::BS_WAIT);
			return;
		}
		m_pSosed->SetHeadSeeObject(m_pTV);
		UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
		pBeh->UpdateLaunchedBehavior();
		UAnimationAsset* pAnimation = m_pTV->AnimSit;
		if (m_nCountSeeTV % 2 != 0)
		{
			switch (FMath::RandRange(0, 2))
			{
			case 0:
				pAnimation = m_pTV->AnimRandom1;
				break;
			case 1:
				pAnimation = m_pTV->AnimRandom2;
				break;
			default:
				pAnimation = m_pTV->AnimRandom3;
				break;
			}
		}
		pBeh->FastInit(pAnimation, 1, false);
		++m_nCountSeeTV;
		break;
	}

	case EBehaviorState::BS_WAIT:
		CreateBehavior<UBehMove>(this)->FastInit2(m_pTV, 360.0f);
		SetState(EBehaviorState::BS_RETURN);
		break;

	case EBehaviorState::BS_RETURN:
		if (bOk)
		{
			m_pSosed->RotationToPoint(vPosTV);
			CreateBehavior<UBehAnim>(this)->FastInit(m_pTV->AnimOnOff, 1, true);
			SetState(EBehaviorState::BS_END);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;

	case EBehaviorState::BS_END:
		Finish(EBehaviorExitCode::CODE_OK);
		break;

	default:
		break;
	}
}

bool UBehTV::SelectPlaceSitDown()
{
	const FVector vPosTV = m_pTV->GetActorLocation();
	const FVector vDirTV = m_pTV->GetActorRotation().Vector().GetSafeNormal();

	// Beds and chairs that already look at the screen.
	for (TObjectIterator<ABed> it; it; ++it)
	{
		ABed* pActor = *it;
		if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && IsInFrontOfTV(pActor->GetActorLocation(), vPosTV, vDirTV)
			&& FVector::DotProduct(pActor->GetActorRotation().Vector().GetSafeNormal(), vDirTV) < -0.5f)
		{
			m_pBed = pActor;
			CreateBehavior<UBehMove>(this)->FastInit2(m_pBed, 360.0f);
			SetState(EBehaviorState::BS_MOVE_OBJECT);
			return true;
		}
	}
	for (TObjectIterator<AChair> it; it; ++it)
	{
		AChair* pActor = *it;
		if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && IsInFrontOfTV(pActor->GetActorLocation(), vPosTV, vDirTV)
			&& FVector::DotProduct(pActor->GetActorRotation().Vector().GetSafeNormal(), vDirTV) < -0.5f)
		{
			m_pChair = pActor;
			m_SetRotChair = pActor->GetActorRotation();
			CreateBehavior<UBehMove>(this)->FastInit2(m_pChair, 360.0f);
			SetState(EBehaviorState::BS_MOVE_OBJECT);
			return true;
		}
	}

	// Any other chair in front of the screen has to be turned first.
	for (TObjectIterator<AChair> it; it; ++it)
	{
		AChair* pActor = *it;
		if (pActor->IsActorInitialized() && pActor->HasActorBegunPlay() && IsInFrontOfTV(pActor->GetActorLocation(), vPosTV, vDirTV))
		{
			m_pChair = pActor;
			CreateBehavior<UBehMove>(this)->FastInit2(m_pChair, 360.0f);
			m_pChair->GetPrimitiveComponent()->SetSimulatePhysics(false);
			m_bNeedTransformChair = true;
			SetState(EBehaviorState::BS_MOVE_OBJECT);
			return true;
		}
	}
	return false;
}

void UBehTV::OnDestroy()
{
	m_pSosed->ResetAnims();
	m_pSosed->SetHeadSeeObject(nullptr);
	if (m_eState == EBehaviorState::BS_TO_STAND)
	{
		m_pSosed->DropObject(m_pTV);
	}
	if (m_pChair && !m_pChair->GetPrimitiveComponent()->IsSimulatingPhysics())
	{
		m_pChair->GetPrimitiveComponent()->SetSimulatePhysics(true);
	}
}
