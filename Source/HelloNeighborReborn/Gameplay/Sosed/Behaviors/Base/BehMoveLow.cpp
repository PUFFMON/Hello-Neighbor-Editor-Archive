#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveLow.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Gameplay/Sosed/Behaviors/BehCleanObject.h"
#include "Gameplay/Sosed/Behaviors/BehPushActor.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveForced.h"
#include "Gameplay/Sosed/Behaviors/Hunt/ControlPoint.h"

UBehMoveLow::UBehMoveLow()
	: m_pTarget(NULL)
	, m_pPathFollowing(NULL)
	, m_fBuildTime(1.0f)
	, m_pBlockedBy(NULL)
	, m_bNoForced(false)
{
	m_strName = TEXT("BehMoveLow");
	m_eClassType = BEH_MOVELOW;
}

void UBehMoveLow::OnStart()
{
	if (m_pTarget)
	{
		AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTarget);
		if (!pFlatActor)
		{
			m_vLocation = m_pTarget->GetActorLocation();
		}
		else if (pFlatActor->GetFlatComponent()->SosedPoints.Num() == 0)
		{
			m_vLocation = pFlatActor->GetCenter();
		}
		else
		{
			m_vLocation = pFlatActor->GetFlatComponent()->CalcTargetLocation(m_pSosed);
		}
	}
	m_pSosed->ProjectPoint(m_vLocation, m_vLocation);
	UPathFollowingComponent* pPathFollowing = NULL;
	m_pSosed->GetController()->InitNavigationControl(pPathFollowing);
	m_pPathFollowing = Cast<USosedPathFollowingComponent>(pPathFollowing);
	m_hMoveBlocked = m_pPathFollowing->OnMoveBlocked.AddUObject(this, &UBehMoveLow::OnMoveBlocked);
	m_hPathFinished = m_pPathFollowing->OnRequestFinished.AddUObject(this, &UBehMoveLow::OnPathFinished);
	m_QueryFilter = m_pSosed->CreateQueryFilter(m_nFilter);
	m_bRetried = false;
	// the last steps the move before left, when he has not moved since
	if (m_pSosed->m_bLowMove)
	{
		if ((m_pSosed->GetActorLocation() - m_pSosed->m_vLowMove).Size2D() < 5.0f)
		{
			m_nState = 1;
			UBehMoveForced* pBehavior = CreateBehavior<UBehMoveForced>(this);
			pBehavior->m_vLocation = m_pSosed->m_vLowMove;
			pBehavior->m_fYaw = -1.0f;
			return;
		}
		m_pSosed->m_bLowMove = false;
		m_pSosed->m_vLowMove = FVector::ZeroVector;
	}
	m_nState = 2;
}

void UBehMoveLow::OnDestroy()
{
	if (m_pPathFollowing)
	{
		m_pPathFollowing->OnRequestFinished.Remove(m_hPathFinished);
	}
	if (m_pPathFollowing)
	{
		m_pPathFollowing->OnMoveBlocked.Remove(m_hMoveBlocked);
	}
	m_pSosed->GetWorld()->GetNavigationSystem()->AbortAsyncFindPathRequest(m_nQueryID);
}

void UBehMoveLow::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 1)
	{
		// the last steps done: now the path
		m_pSosed->m_bLowMove = false;
		m_pSosed->m_vLowMove = FVector::ZeroVector;
		m_nState = 2;
		return;
	}
	if (m_nState == 13)
	{
		// the way cleared: the path once more
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_bRetried = true;
		m_fBuildTime = 1.0f;
		m_nState = 2;
		return;
	}
	if (m_nState != 5)
	{
		return;
	}
	// there: turned to the point, else to the target
	if (m_pTarget)
	{
		AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTarget);
		if (pFlatActor && pFlatActor->GetFlatComponent()->SosedPoints.Num() > 0)
		{
			m_pSosed->SetAngle(pFlatActor->GetFlatComponent()->CalcTargetYaw(m_pSosed));
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		m_pSosed->SetAngle((m_pTarget->GetRootComponent()->Bounds.GetBox().GetCenter() - m_pSosed->GetActorLocation()).GetSafeNormal().ToOrientationRotator().Yaw);
	}
	m_eExitCode = SUCCESS_CODE;
}

void UBehMoveLow::OnTick(float DeltaTime)
{
	if (m_nState == 2)
	{
		m_fBuildTime -= DeltaTime;
		if (UNavigationSystem::IsNavigationBeingBuilt(m_pSosed->GetWorld()) && m_fBuildTime >= 0.0f)
		{
			// waiting for the navigation: a jump ahead every 7 seconds
			m_fStuckTime += DeltaTime;
			if (m_fStuckTime > 7.0f)
			{
				m_fStuckTime = 0.0f;
				m_pSosed->Jump();
				m_pSosed->AddMovementInput(m_pSosed->GetActorForwardVector(), 1.0f, false);
			}
			return;
		}
		m_fStuckTime = 0.0f;
		float fRadius = 120.0f;
		if (m_pTarget)
		{
			fRadius = FMath::Max(120.0f, m_pTarget->GetRootComponent()->Bounds.SphereRadius);
		}
		if (!FindNavPoint(m_vLocation, fRadius, m_vGoal))
		{
			m_vGoal = m_vLocation;
			m_eExitCode = FAILED_CODE;
			return;
		}
		ANavigationData* pNavData = GetNavData(m_pSosed);
		FPathFindingQuery Query(*m_pSosed, *pNavData, m_pSosed->GetActorLocation(), m_vGoal, m_QueryFilter);
		FNavPathQueryDelegate Delegate;
		Delegate.BindUObject(this, &UBehMoveLow::OnFindPath);
		m_nQueryID = m_pSosed->GetWorld()->GetNavigationSystem()->FindPathAsync(m_pSosed->GetNavAgentPropertiesRef(), Query, Delegate);
		m_nState = 3;
		return;
	}
	if (m_nState != 4)
	{
		return;
	}
	// stuck: the path once more, then failed
	if (m_pSosed->GetVelocity().Size() > 5.0f)
	{
		m_fStuckTime = 0.0f;
		return;
	}
	m_fStuckTime += DeltaTime;
	if (m_fStuckTime < 2.0f)
	{
		return;
	}
	if (!m_bRetried)
	{
		m_nState = 2;
		m_bRetried = true;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

// He hits what he goes to: there
bool UBehMoveLow::OnHit(AActor* pActor)
{
	if (pActor && pActor == m_pTarget)
	{
		m_eExitCode = SUCCESS_CODE;
	}
	return true;
}

bool UBehMoveLow::FindNavPoint(const FVector& vLocation, float fMaxRadius, FVector& vResult)
{
	ANavigationData* pNavData = m_pSosed->GetWorld()->GetNavigationSystem()->GetNavDataForProps(m_pSosed->GetNavAgentPropertiesRef());
	TArray<FVector> Points;
	float fRadius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
	FNavLocation NavLocation;
	if (m_pSosed->GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(vLocation, NavLocation, FVector::ZeroVector, pNavData, m_QueryFilter))
	{
		if (!IsObstacle(FVector(NavLocation.Location.X, NavLocation.Location.Y, vLocation.Z), vLocation))
		{
			Points.Add(NavLocation.Location);
		}
	}
	if (m_nFilter == 4)
	{
		fMaxRadius *= 3.0f;
	}
	// circles around the location, larger each time
	for (; fRadius < fMaxRadius; fRadius += 50.0f)
	{
		float fAngle = 0.0f;
		do
		{
			FVector vPoint(FMath::Sin(fAngle) * fRadius + vLocation.X, FMath::Cos(fAngle) * fRadius + vLocation.Y, vLocation.Z);
			FVector vProjected;
			if (m_pSosed->ProjectPoint(vPoint, vProjected))
			{
				if (m_pSosed->GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(vProjected, NavLocation, FVector::ZeroVector, pNavData, m_QueryFilter))
				{
					if (!IsObstacle(FVector(NavLocation.Location.X, NavLocation.Location.Y, vLocation.Z), vLocation))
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
		if (m_nFilter != 4)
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

bool UBehMoveLow::IsObstacle(const FVector& vFrom, const FVector& vTo)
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
		else if (CheckHeight(pActor))
		{
			UPrimitiveComponent* pComponent = Cast<UPrimitiveComponent>(pActor->GetRootComponent());
			if (pComponent)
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
	if (m_nState != 3)
	{
		return;
	}
	bool bPath = false;
	if (Result == ENavigationQueryResult::Success)
	{
		float fTolerance = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.1f;
		if (m_pTarget)
		{
			fTolerance += FMath::Max(m_pTarget->GetRootComponent()->Bounds.SphereRadius, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 2.1f);
		}
		// the path ends at the goal, on its floor, with nothing between them
		const FNavPathPoint& Last = Path->GetPathPoints().Last();
		bPath = (Last.Location - m_vGoal).Size2D() < fTolerance &&
			FMath::Abs(m_vGoal.Z - Last.Location.Z) <= m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.5f && !IsObstacle(m_vGoal, Last.Location);
	}
	if (!bPath && m_nFilter != 4)
	{
		if (!UNavigationSystem::IsNavigationBeingBuilt(m_pSosed->GetWorld()) || m_fBuildTime < 0.0f)
		{
			m_eExitCode = FAILED_CODE;
		}
		else
		{
			m_nState = 2;
			m_fBuildTime = 1.0f;
		}
		return;
	}
	m_nState = 4;
	FAIMoveRequest MoveRequest;
	m_RequestID = m_pPathFollowing->RequestMove(MoveRequest, Path);
	m_fStuckTime = 0.0f;
}

void UBehMoveLow::OnMoveBlocked(const FHitResult& Hit)
{
	m_pBlockedBy = Cast<AFlatActor>(Hit.GetActor());
}

void UBehMoveLow::OnPathFinished(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	if (!m_RequestID.IsEquivalent(RequestID))
	{
		return;
	}
	FVector vLocation = m_pSosed->GetActorLocation();
	if (!(Result.Flags & FPathFollowingResultFlags::Success))
	{
		if (Result.Code != EPathFollowingResult::Aborted)
		{
			if (Result.Code != EPathFollowingResult::Blocked || !m_pBlockedBy)
			{
				// off the path: the way cleared, turned to the nearest nav link (not with the static filter)
				if (m_nFilter != 0)
				{
					RotateToNavLink();
					CreateBehavior<UBehCleanObject>(this);
					m_nState = 13;
					return;
				}
				m_eExitCode = FAILED_CODE;
				return;
			}
		}
		else if ((m_vGoal - vLocation).Size2D() < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.2f &&
			FMath::Abs(m_vGoal.Z - vLocation.Z) < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.2f)
		{
			// aborted at the goal: as there
			Arrived(vLocation);
			return;
		}
		// something in the way: pushed away
		if (m_pBlockedBy)
		{
			m_pSosed->RotateTo(m_pBlockedBy->GetActorLocation());
			m_nState = 13;
			CreateBehavior<UBehPushActor>(this)->m_pObject = m_pBlockedBy;
			m_pBlockedBy = NULL;
			return;
		}
		// aborted by a new request of the path following itself
		if ((Result.Flags & FPathFollowingResultFlags::UserAbort) && (Result.Flags & FPathFollowingResultFlags::NewRequest) && !(Result.Flags & FPathFollowingResultFlags::ForcedScript))
		{
			CreateBehavior<UBehCleanObject>(this);
			m_nState = 13;
			return;
		}
		m_eExitCode = FAILED_CODE;
		return;
	}
	Arrived(vLocation);
}

void UBehMoveLow::Arrived(const FVector& vLocation)
{
	m_pSosed->GetController()->StopMovement();
	m_nState = 5;
	// short of an object's point or a control point: the last steps himself
	AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTarget);
	if (m_pTarget && (pFlatActor ? pFlatActor->GetFlatComponent()->SosedPoints.Num() > 0 : m_pTarget->IsA<AControlPoint>()) &&
		(vLocation - m_vLocation).Size2D() >= 5.0f)
	{
		if (m_nFilter != 4)
		{
			if (!m_bNoForced)
			{
				m_pSosed->m_vLowMove = vLocation;
				m_pSosed->m_bLowMove = true;
				UBehMoveForced* pBehavior = CreateBehavior<UBehMoveForced>(this);
				pBehavior->m_vLocation = m_vLocation;
				pBehavior->m_fYaw = -1.0f;
				return;
			}
			m_eExitCode = SUCCESS_CODE;
			return;
		}
	}
	else if (m_nFilter != 4)
	{
		m_eExitCode = SUCCESS_CODE;
		return;
	}
	// the last mode: the way cleared, turned to the nearest nav link
	RotateToNavLink();
	CreateBehavior<UBehCleanObject>(this);
	m_nState = 13;
}

void UBehMoveLow::RotateToNavLink()
{
	ANavLinkProxy* pNearest = NULL;
	float fNearest = MAX_FLT;
	for (TGameObjectIterator<ANavLinkProxy> It; It; ++It)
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
		m_pSosed->RotateTo(pNearest->GetActorLocation());
	}
}

bool UBehMoveLow::CheckHeight(AActor* pActor)
{
	FVector vSize = pActor->GetRootComponent()->Bounds.GetBox().GetSize();
	return vSize.Z > 150.0f && (vSize.X > 150.0f || vSize.Y > 150.0f);
}

ANavigationData* UBehMoveLow::GetNavData(ASosed* pSosed)
{
	return pSosed->GetWorld()->GetNavigationSystem()->GetNavDataForProps(pSosed->GetNavAgentPropertiesRef());
}
