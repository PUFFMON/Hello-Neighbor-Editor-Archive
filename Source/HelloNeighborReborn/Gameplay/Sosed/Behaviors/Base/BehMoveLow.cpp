// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveLow.h"
#include "Framework/Util.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/BehCleanObject.h"
#include "Gameplay/Sosed/Behaviors/Base/BehPushActor.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveForced.h"
#include "Gameplay/Sosed/ControlPoint.h"
#include "Gameplay/Sosed/NavQueryFilterDynamic.h"
#include "Gameplay/Sosed/NavQueryFilterDynamicBlock.h"
#include "Gameplay/Sosed/NavQueryFilterDynamicTraps.h"
#include "Gameplay/Sosed/NavQueryFilterStatic.h"

UBehMoveLow::UBehMoveLow()
{
	m_pTargetObject = nullptr;
	m_pPathFollowingComponent = nullptr;
	m_fWaitBuiltNavigation = 1.0f;
	m_pBlockActor = nullptr;
	m_bIgnoreMoveForced = false;
	SetDebugName(TEXT("BehMoveLow"));
	m_eClassType = EBehaviorClassType::BEH_MOVELOW;
}

void UBehMoveLow::OnStart()
{
	if (m_pTargetObject)
	{
		AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTargetObject);
		if (!pFlatActor)
		{
			m_vFinalPoint = m_pTargetObject->GetActorLocation();
		}
		else if (pFlatActor->GetFlatComponent()->SosedPoints.Num() == 0)
		{
			m_vFinalPoint = pFlatActor->GetCenter();
		}
		else
		{
			m_vFinalPoint = pFlatActor->GetFlatComponent()->CalcSonLocation(m_pSosed);
		}
	}
	m_pSosed->ProjectPointToNavigation(m_vFinalPoint, m_vFinalPoint);
	UPathFollowingComponent* pPathFollowing = nullptr;
	m_pSosed->GetController()->InitNavigationControl(pPathFollowing);
	m_pPathFollowingComponent = Cast<USosedPathFollowingComponent>(pPathFollowing);
	m_DelegateHandleBlock = m_pPathFollowingComponent->OnMoveBlock.AddUObject(this, &UBehMoveLow::OnMoveBlock);
	m_DelegateHandle = m_pPathFollowingComponent->OnRequestFinished.AddUObject(this, &UBehMoveLow::OnMoveFinished);
	SharedNavigationFilter = CreatePathFilter(m_eQueryFilter);
	tryAgain = false;
	if (m_pSosed->IsMointhExists())
	{
		if ((m_pSosed->GetActorLocation() - m_pSosed->GetMoint()).Size2D() < 5.0f)
		{
			m_eState = EBehaviorState::BS_FIRST_HIT;
			CreateBehavior<UBehMoveForced>(this)->FastInit(m_pSosed->GetMoint(), -1.0f);
			return;
		}
		m_pSosed->SetMoint(false, FVector::ZeroVector);
	}
	m_eState = EBehaviorState::BS_WAIT;
}

void UBehMoveLow::OnDestroy()
{
	if (m_pPathFollowingComponent)
	{
		m_pPathFollowingComponent->OnRequestFinished.Remove(m_DelegateHandle);
	}
	if (m_pPathFollowingComponent)
	{
		m_pPathFollowingComponent->OnMoveBlock.Remove(m_DelegateHandleBlock);
	}
	m_pSosed->GetWorld()->GetNavigationSystem()->AbortAsyncFindPathRequest(m_nFindRequestID);
}

void UBehMoveLow::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_FIRST_HIT)
	{
		m_pSosed->SetMoint(false, FVector::ZeroVector);
		m_eState = EBehaviorState::BS_WAIT;
		return;
	}
	if (m_eState == EBehaviorState::BS_WAIT_ACTION)
	{
		if (eExitCode != EBehaviorExitCode::CODE_OK)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		tryAgain = true;
		m_fWaitBuiltNavigation = 1.0f;
		m_eState = EBehaviorState::BS_WAIT;
		return;
	}
	if (m_eState != EBehaviorState::BS_LAST_HIT)
	{
		return;
	}
	if (m_pTargetObject)
	{
		AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTargetObject);
		if (pFlatActor && pFlatActor->GetFlatComponent()->SosedPoints.Num() > 0)
		{
			m_pSosed->SetActorRotationYaw(pFlatActor->GetFlatComponent()->CalcSonRotationYaw(m_pSosed));
			Finish(EBehaviorExitCode::CODE_OK);
			return;
		}
		m_pSosed->SetActorRotationYaw((m_pTargetObject->GetRootComponent()->Bounds.GetBox().GetCenter() - m_pSosed->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
	}
	Finish(EBehaviorExitCode::CODE_OK);
}

void UBehMoveLow::OnTick(float DeltaTime)
{
	if (m_eState == EBehaviorState::BS_WAIT)
	{
		m_fWaitBuiltNavigation -= DeltaTime;
		if (UNavigationSystem::IsNavigationBeingBuilt(m_pSosed->GetWorld()) && m_fWaitBuiltNavigation >= 0.0f)
		{
			noMoveTime += DeltaTime;
			if (noMoveTime > 7.0f)
			{
				noMoveTime = 0.0f;
				m_pSosed->Jump();
				m_pSosed->AddMovementInput(m_pSosed->GetActorForwardVector(), 1.0f, false);
			}
			return;
		}
		noMoveTime = 0.0f;
		float fRadius = 120.0f;
		if (m_pTargetObject)
		{
			fRadius = FMath::Max(120.0f, m_pTargetObject->GetRootComponent()->Bounds.SphereRadius);
		}
		if (!FindPoint(m_vFinalPoint, fRadius, m_vOptimalPoint))
		{
			m_vOptimalPoint = m_vFinalPoint;
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		UNavigationSystem* pNavSystem = m_pSosed->GetWorld()->GetNavigationSystem();
		ANavigationData* pNavData = pNavSystem->GetNavDataForProps(m_pSosed->GetNavAgentPropertiesRef());
		if (m_eQueryFilter == EQueryFilterMode::Improvisation)
		{
			FPathFindingQuery Query(*m_pSosed, *pNavData, m_pSosed->GetActorLocation(), m_vOptimalPoint, SharedNavigationFilter);
			SetState(EBehaviorState::BS_SEARCH);
			FPathFindingResult Result = m_pSosed->GetWorld()->GetNavigationSystem()->FindPathSync(Query);
			OnFindPath(m_nFindRequestID, Result.Result, Result.Path);
			return;
		}
		// tries the filters one by one, from the strictest
		for (int32 i = 0; i < 4; i++)
		{
			FSharedConstNavQueryFilter Filter;
			switch (i)
			{
			case 0:
				Filter = CreatePathFilter(EQueryFilterMode::Static);
				break;
			case 1:
				Filter = CreatePathFilter(EQueryFilterMode::Dynamic);
				break;
			case 2:
				Filter = CreatePathFilter(EQueryFilterMode::DynamicBlock);
				break;
			case 3:
				Filter = CreatePathFilter(EQueryFilterMode::DynamicTraps);
				break;
			}
			FPathFindingQuery Query(*m_pSosed, *pNavData, m_pSosed->GetActorLocation(), m_vOptimalPoint, Filter);
			FPathFindingResult Result = m_pSosed->GetWorld()->GetNavigationSystem()->FindPathSync(Query);
			if (Result.Result == ENavigationQueryResult::Success)
			{
				const float fRadius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
				float fTolerance = fRadius * 1.1f;
				if (m_pTargetObject)
				{
					fTolerance += FMath::Max(m_pTargetObject->GetRootComponent()->Bounds.SphereRadius, fRadius * 2.1f);
				}
				const FNavPathPoint& Last = Result.Path->GetPathPoints().Last();
				if ((Last.Location - m_vOptimalPoint).Size2D() < fTolerance &&
					FMath::Abs(m_vOptimalPoint.Z - Last.Location.Z) <= m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.5f &&
					!IsIntersectWalls(m_vOptimalPoint, Last.Location))
				{
					SetState(EBehaviorState::BS_MOVE);
					m_RequestID = m_pPathFollowingComponent->RequestMove(FAIMoveRequest(m_vFinalPoint), Result.Path);
					noMoveTime = 0.0f;
					return;
				}
			}
		}
		if (UNavigationSystem::IsNavigationBeingBuilt(m_pSosed->GetWorld()) && m_fWaitBuiltNavigation >= 0.0f)
		{
			SetState(EBehaviorState::BS_WAIT);
			m_fWaitBuiltNavigation = 1.0f;
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		return;
	}
	if (m_eState != EBehaviorState::BS_MOVE)
	{
		return;
	}
	if (m_pSosed->GetVelocity().Size() > 5.0f)
	{
		noMoveTime = 0.0f;
		return;
	}
	noMoveTime += DeltaTime;
	if (noMoveTime < 2.0f)
	{
		return;
	}
	if (!tryAgain)
	{
		m_eState = EBehaviorState::BS_WAIT;
		tryAgain = true;
		return;
	}
	Finish(EBehaviorExitCode::CODE_FAILED);
}

bool UBehMoveLow::OnHitObject(const AActor* pActor)
{
	if (pActor && pActor == m_pTargetObject)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	return true;
}

bool UBehMoveLow::FindPoint(const FVector& vLocation, float fMaxRadius, FVector& vResult)
{
	ANavigationData* pNavData = m_pSosed->GetWorld()->GetNavigationSystem()->GetNavDataForProps(m_pSosed->GetNavAgentPropertiesRef());
	TArray<FVector> Points;
	float fRadius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
	FNavLocation NavLocation;
	if (m_pSosed->GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(vLocation, NavLocation, FVector::ZeroVector, pNavData, SharedNavigationFilter))
	{
		if (!IsIntersectWalls(FVector(NavLocation.Location.X, NavLocation.Location.Y, vLocation.Z), vLocation))
		{
			Points.Add(NavLocation.Location);
		}
	}
	if (m_eQueryFilter == EQueryFilterMode::Improvisation)
	{
		fMaxRadius *= 3.0f;
	}
	for (; fRadius < fMaxRadius; fRadius += 50.0f)
	{
		float fAngle = 0.0f;
		do
		{
			FVector vPoint(FMath::Sin(fAngle) * fRadius + vLocation.X, FMath::Cos(fAngle) * fRadius + vLocation.Y, vLocation.Z);
			FVector vProjected;
			if (m_pSosed->ProjectPointToNavigation(vPoint, vProjected))
			{
				if (m_pSosed->GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(vProjected, NavLocation, FVector::ZeroVector, pNavData, SharedNavigationFilter))
				{
					if (!IsIntersectWalls(FVector(NavLocation.Location.X, NavLocation.Location.Y, vLocation.Z), vLocation))
					{
						Points.Add(NavLocation.Location);
					}
				}
			}
			fAngle += PI / 16;
		} while (fAngle < 2 * PI);
		if (Points.Num() > 0)
		{
			break;
		}
	}
	if (Points.Num() == 0)
	{
		if (m_eQueryFilter != EQueryFilterMode::Improvisation)
		{
			return false;
		}
		vResult = vLocation;
		return true;
	}
	int32 nNearest = -1;
	float fNearest = 0.0f;
	for (int32 i = 0; i < Points.Num(); i++)
	{
		float fDistance = (Points[i] - vLocation).Size();
		if (nNearest < 0 || fDistance < fNearest)
		{
			fNearest = fDistance;
			nNearest = i;
		}
	}
	vResult = Points[nNearest];
	return true;
}

bool UBehMoveLow::IsIntersectWalls(const FVector& vFrom, const FVector& vTo)
{
	TArray<FOverlapResult> Overlaps;
	TArray<UPrimitiveComponent*> Components;
	FCollisionShape Shape = FCollisionShape::MakeSphere((vFrom - vTo).Size() * 0.5f);
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, (vFrom + vTo) * 0.5f, FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, FCollisionQueryParams::DefaultQueryParam);
	for (int32 j = 0; j < Overlaps.Num(); j++)
	{
		AActor* pActor = Overlaps[j].GetActor();
		if (!pActor)
		{
			UPrimitiveComponent* pComponent = Overlaps[j].GetComponent();
			if (pComponent && pComponent->Mobility == EComponentMobility::Static)
			{
				Components.Add(pComponent);
			}
		}
		else if (pActor->GetRootComponent()->Bounds.GetBox().GetSize().Z > 150.0f && (pActor->GetRootComponent()->Bounds.GetBox().GetSize().X > 150.0f || pActor->GetRootComponent()->Bounds.GetBox().GetSize().Y > 150.0f))
		{
			UPrimitiveComponent* pComponent = Cast<UPrimitiveComponent>(pActor->GetRootComponent());
			if (pComponent && pComponent->Mobility == EComponentMobility::Static)
			{
				Components.Add(pComponent);
			}
		}
	}
	for (int32 i = 0; i < Components.Num(); i++)
	{
		if (Components[i])
		{
			FHitResult Hit;
			if (Components[i]->LineTraceComponent(Hit, vFrom, vTo, FCollisionQueryParams()))
			{
				return true;
			}
		}
	}
	return false;
}

void UBehMoveLow::OnFindPath(uint32 nQueryID, ENavigationQueryResult::Type Result, FNavPathSharedPtr Path)
{
	if (m_eState != EBehaviorState::BS_SEARCH)
	{
		return;
	}
	bool bPath = false;
	if (Result == ENavigationQueryResult::Success)
	{
		float fTolerance = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.1f;
		if (m_pTargetObject)
		{
			fTolerance += FMath::Max(m_pTargetObject->GetRootComponent()->Bounds.SphereRadius, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 2.1f);
		}
		const FNavPathPoint& Last = Path->GetPathPoints().Last();
		bPath = (Last.Location - m_vOptimalPoint).Size2D() < fTolerance &&
			FMath::Abs(m_vOptimalPoint.Z - Last.Location.Z) <= m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.5f && !IsIntersectWalls(m_vOptimalPoint, Last.Location);
	}
	if (!bPath && m_eQueryFilter != EQueryFilterMode::Improvisation)
	{
		if (!UNavigationSystem::IsNavigationBeingBuilt(m_pSosed->GetWorld()) || m_fWaitBuiltNavigation < 0.0f)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		else
		{
			m_eState = EBehaviorState::BS_WAIT;
			m_fWaitBuiltNavigation = 1.0f;
		}
		return;
	}
	m_eState = EBehaviorState::BS_MOVE;
	m_RequestID = m_pPathFollowingComponent->RequestMove(FAIMoveRequest(m_vFinalPoint), Path);
	noMoveTime = 0.0f;
}

void UBehMoveLow::OnMoveBlock(const FHitResult& Hit)
{
	m_pBlockActor = Cast<AFlatActor>(Hit.GetActor());
}

void UBehMoveLow::OnMoveFinished(FAIRequestID requestId, const FPathFollowingResult& result)
{
	if (!m_RequestID.IsEquivalent(requestId))
	{
		return;
	}
	const FVector vLocation = m_pSosed->GetActorLocation();
	// stopped next to the place also counts as arrived
	const bool bNear = result.Code == EPathFollowingResult::Aborted &&
		(m_vOptimalPoint - vLocation).Size2D() < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.2f &&
		FMath::Abs(m_vOptimalPoint.Z - vLocation.Z) < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.2f;
	if (!result.IsSuccess() && !bNear)
	{
		if (m_pBlockActor && (result.Code == EPathFollowingResult::Aborted || result.Code == EPathFollowingResult::Blocked))
		{
			m_pSosed->RotationToPoint(m_pBlockActor->GetActorLocation());
			SetState(EBehaviorState::BS_WAIT_ACTION);
			CreateBehavior<UBehPushActor>(this)->Initialize(m_pBlockActor);
			m_pBlockActor = nullptr;
		}
		else if (result.Code == EPathFollowingResult::Aborted)
		{
			if (result.HasFlag(FPathFollowingResultFlags::UserAbort) && result.HasFlag(FPathFollowingResultFlags::NewRequest) && !result.HasFlag(FPathFollowingResultFlags::ForcedScript))
			{
				CreateBehavior<UBehCleanObject>(this);
				SetState(EBehaviorState::BS_WAIT_ACTION);
			}
			else
			{
				Finish(EBehaviorExitCode::CODE_FAILED);
			}
		}
		else if (m_eQueryFilter != EQueryFilterMode::Static)
		{
			RotateInNavLinkProxy();
			CreateBehavior<UBehCleanObject>(this);
			SetState(EBehaviorState::BS_WAIT_ACTION);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		return;
	}
	m_pSosed->GetController()->StopMovement();
	m_eState = EBehaviorState::BS_LAST_HIT;
	AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTargetObject);
	if (m_pTargetObject && (pFlatActor ? pFlatActor->GetFlatComponent()->SosedPoints.Num() > 0 : m_pTargetObject->IsA<AControlPoint>()) &&
		(vLocation - m_vFinalPoint).Size2D() >= 5.0f)
	{
		if (m_eQueryFilter != EQueryFilterMode::Improvisation)
		{
			if (!m_bIgnoreMoveForced)
			{
				m_pSosed->SetMoint(true, vLocation);
				CreateBehavior<UBehMoveForced>(this)->FastInit(m_vFinalPoint, -1.0f);
				return;
			}
			Finish(EBehaviorExitCode::CODE_OK);
			return;
		}
	}
	else if (m_eQueryFilter != EQueryFilterMode::Improvisation)
	{
		Finish(EBehaviorExitCode::CODE_OK);
		return;
	}
	RotateInNavLinkProxy();
	CreateBehavior<UBehCleanObject>(this);
	m_eState = EBehaviorState::BS_WAIT_ACTION;
}

void UBehMoveLow::RotateInNavLinkProxy()
{
	ANavLinkProxy* pNearest = nullptr;
	float fNearest = MAX_FLT;
	for (TObjectIterator<ANavLinkProxy> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->HasActorBegunPlay())
		{
			const float fDistance = (m_pSosed->GetActorLocation() - It->GetActorLocation()).Size();
			if (fDistance < fNearest)
			{
				pNearest = *It;
				fNearest = fDistance;
			}
		}
	}
	if (pNearest)
	{
		m_pSosed->RotationToPoint(pNearest->GetActorLocation());
	}
}

FSharedConstNavQueryFilter UBehMoveLow::CreatePathFilter(EQueryFilterMode eFilter)
{
	ANavigationData* pNavData = GetWorld()->GetNavigationSystem()->GetNavDataForProps(m_pSosed->GetController()->GetNavAgentPropertiesRef());
	switch (eFilter)
	{
	case EQueryFilterMode::Static:
		return UNavigationQueryFilter::GetQueryFilter(*pNavData, TSubclassOf<UNavigationQueryFilter>(UNavQueryFilterStatic::StaticClass()));
	case EQueryFilterMode::Dynamic:
		return UNavigationQueryFilter::GetQueryFilter(*pNavData, TSubclassOf<UNavigationQueryFilter>(UNavQueryFilterDynamic::StaticClass()));
	case EQueryFilterMode::DynamicTraps:
		return UNavigationQueryFilter::GetQueryFilter(*pNavData, TSubclassOf<UNavigationQueryFilter>(UNavQueryFilterDynamicTraps::StaticClass()));
	default:
		return UNavigationQueryFilter::GetQueryFilter(*pNavData, TSubclassOf<UNavigationQueryFilter>(UNavQueryFilterDynamicBlock::StaticClass()));
	}
}

UBehMoveLow* UBehMoveLow::FastInit(const FVector& _location, EQueryFilterMode eQueryFilter, bool bIgnoreMoveForced)
{
	m_vFinalPoint = _location;
	m_eQueryFilter = eQueryFilter;
	m_bIgnoreMoveForced = bIgnoreMoveForced;
	return this;
}

UBehMoveLow* UBehMoveLow::FastInit2(AActor* _pTarget, EQueryFilterMode eQueryFilter, bool bIgnoreMoveForced)
{
	m_pTargetObject = _pTarget;
	m_eQueryFilter = eQueryFilter;
	m_bIgnoreMoveForced = bIgnoreMoveForced;
	return this;
}
