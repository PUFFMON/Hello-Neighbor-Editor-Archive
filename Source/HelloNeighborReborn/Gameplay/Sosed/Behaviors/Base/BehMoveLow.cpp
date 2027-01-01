#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveLow.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Door.h"
#include "EngineUtils.h"
#include "Landscape.h"
#include "GameFramework/WorldSettings.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveForced.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveDir.h"
#include "Gameplay/Sosed/Behaviors/Hunt/ControlPoint.h"

UBehMoveLow::UBehMoveLow()
	: m_pTarget(NULL)
	, m_pPathFollowing(NULL)
	, m_fBuildTime(0.1f)
	, m_pBlockedBy(NULL)
	, m_bNoForced(false)
{
	m_nQueryID = 0;
	m_nFilter = 0;
	m_fStuckTime = 0.0f;
	m_bRetried = false;
	m_fBestRemainingDistance = MAX_FLT;
	m_nRecoveryAttempts = 0;
	m_strName = TEXT("BehMoveLow");
	m_eClassType = BEH_MOVELOW;
}

void UBehMoveLow::OnStart()
{
	ADoor* TargetDoor = Cast<ADoor>(m_pTarget);
	if (TargetDoor && !TargetDoor->CanNeighborUse()) { m_eExitCode = FAILED_CODE; return; }
	if (!m_pSosed->GetController() || !GetNavData(m_pSosed)) { m_eExitCode = FAILED_CODE; return; }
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
	if (!m_pPathFollowing) { m_eExitCode = FAILED_CODE; return; }
	m_hMoveBlocked = m_pPathFollowing->OnMoveBlocked.AddUObject(this, &UBehMoveLow::OnMoveBlocked);
	m_hPathFinished = m_pPathFollowing->OnMoveFinished.AddUObject(this, &UBehMoveLow::OnPathFinished);
	m_QueryFilter = m_pSosed->CreateQueryFilter(m_nFilter);
	if (m_nFilter == 5) m_QueryFilter = m_pSosed->CreateHouseQueryFilter();
	m_bRetried = false;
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
	m_nState = 0;
	if (m_pPathFollowing)
	{
		m_pPathFollowing->OnMoveFinished.Remove(m_hPathFinished);
	}
	if (m_pPathFollowing)
	{
		m_pPathFollowing->OnMoveBlocked.Remove(m_hMoveBlocked);
	}
	if (m_nQueryID && GetWorld() && GetWorld()->GetNavigationSystem())
	{
		GetWorld()->GetNavigationSystem()->AbortAsyncFindPathRequest(m_nQueryID);
		m_nQueryID = 0;
	}
	if (IsValid(m_pPathFollowing) && m_RequestID.IsValid())
	{
		m_pPathFollowing->AbortMove(TEXT("Behavior ended"), m_RequestID, true, true);
	}
}

void UBehMoveLow::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 1)
	{
		m_pSosed->m_bLowMove = false;
		m_pSosed->m_vLowMove = FVector::ZeroVector;
		m_nState = 2;
		return;
	}
	if (m_nState == 13)
	{
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_bRetried = true;
		m_fBuildTime = 0.1f;
		m_nState = 2;
		return;
	}
	if (m_nState != 5)
	{
		return;
	}
	if (eExitCode != SUCCESS_CODE) { m_eExitCode = FAILED_CODE; return; }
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
		if (!pNavData) { m_eExitCode = FAILED_CODE; return; }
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
	const FVector Location = m_pSosed->GetActorLocation();
	const float HalfHeight = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const float ArrivalRadius = FMath::Max(5.0f, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.5f);
	if ((Location - m_vGoal).Size2D() <= ArrivalRadius &&
		FMath::Abs(Location.Z - HalfHeight - m_vGoal.Z) <= m_pSosed->GetCharacterMovement()->MaxStepHeight)
	{
		Arrived(Location);
		return;
	}
	if (m_pParent)
	{
		FVector Next = m_pPathFollowing->GetCurrentTargetLocation();
		const FNavPathSharedPtr Route = m_pPathFollowing->GetPath();
		if ((Next - Location).Size2D() < ArrivalRadius && Route.IsValid())
		{
			const int32 After = (int32)m_pPathFollowing->GetNextPathIndex() + 1;
			if (Route->GetPathPoints().IsValidIndex(After)) Next = Route->GetPathPoints()[After].Location;
		}
		const FVector Direction = (Next - Location).GetSafeNormal2D();
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(m_pSosed);
		FHitResult Hit;
		const float Reach = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() + 100.0f;
		if (GetWorld()->LineTraceSingleByChannel(Hit, Location, Location + Direction * Reach,
			m_pSosed->GetCapsuleComponent()->GetCollisionObjectType(), Params))
		{
			if (ADoor* Door = Cast<ADoor>(Hit.GetActor()))
			{
				if (!Door->CanNeighborUse()) { m_eExitCode = FAILED_CODE; return; }
				m_pParent->NotifyHit(Door);
				if (m_eExitCode != UNKNOWN_CODE) return;
			}
		}
		for (TActorIterator<ADoor> It(GetWorld()); It; ++It)
		{
			ADoor* Door = *It;
			if (!Door->CanNeighborUse() || Door->m_fBlockTime > 0.0f ||
				Door->CheckFront(Location) == Door->CheckFront(Next)) continue;
			const FVector A = Door->GetLeftPoint(), B = Door->GetRightPoint();
			const FVector Near = (Location - A).SizeSquared2D() < (Location - B).SizeSquared2D() ? A : B;
			if ((Location - Near).Size2D() > m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() + 35.0f ||
				FMath::Abs(Location.Z - Near.Z) > HalfHeight) continue;
			m_pParent->NotifyHit(Door);
			if (m_eExitCode != UNKNOWN_CODE) return;
		}
	}
	const FVector CurrentLocation = m_pSosed->GetActorLocation();
	float Remaining = (m_pPathFollowing->GetCurrentTargetLocation() - CurrentLocation).Size2D();
	const FNavPathSharedPtr CurrentPath = m_pPathFollowing->GetPath();
	if (CurrentPath.IsValid())
	{
		const TArray<FNavPathPoint>& Points = CurrentPath->GetPathPoints();
		for (int32 i = (int32)m_pPathFollowing->GetNextPathIndex(); i + 1 < Points.Num(); ++i)
			Remaining += (Points[i + 1].Location - Points[i].Location).Size2D();
	}
	if (Remaining < m_fBestRemainingDistance - 10.0f)
	{
		m_fBestRemainingDistance = Remaining;
		m_fStuckTime = 0.0f;
		return;
	}
	m_fStuckTime += DeltaTime;
	if (m_fStuckTime < 1.5f)
	{
		return;
	}
	if (TryRecoverMove()) return;
	if (!m_bRetried)
	{
		m_pPathFollowing->OnMoveFinished.Remove(m_hPathFinished);
		m_pPathFollowing->AbortMove(TEXT("Rebuilding a blocked path"), m_RequestID, true, true);
		m_hPathFinished = m_pPathFollowing->OnMoveFinished.AddUObject(this, &UBehMoveLow::OnPathFinished);
		m_nState = 2;
		m_bRetried = true;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

bool UBehMoveLow::TryRecoverMove()
{
	for (TActorIterator<ADoor> DoorIt(GetWorld()); DoorIt; ++DoorIt)
	{
		ADoor* Door = *DoorIt;
		const FVector DL = Door->GetActorLocation(), SL = m_pSosed->GetActorLocation();
		if (!Door->CanNeighborUse() || Door->IsLock() || (Door->GetDoorState() != EDoorState::DS_CLOSE && Door->GetDoorState() != EDoorState::DS_CLOSING)) continue;
		if ((DL - SL).Size2D() > 170.0f || FMath::Abs(DL.Z - SL.Z) > 150.0f) continue;
		Door->SetDoorState(EDoorState::DS_OPENING, m_pSosed, 0.0f);
		m_fStuckTime = 0.0f;
		return true;
	}
	static const bool bPortRecovery = !FParse::Param(FCommandLine::Get(), TEXT("HNNoRecover"));
	if (!bPortRecovery || m_nRecoveryAttempts >= 5 || !IsValid(m_pPathFollowing)) return false;
	UNavigationSystem* Nav = GetWorld()->GetNavigationSystem();
	ANavigationData* Data = GetNavData(m_pSosed);
	if (!Nav || !Data) return false;
	const FVector Start = m_pSosed->GetActorLocation();
	const float HalfHeight = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const float Radius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
	FVector Forward = (m_vGoal - Start).GetSafeNormal2D();
	if (Forward.IsNearlyZero()) return false;
	AFlatActor* Blocker = IsValid(m_pBlockedBy) ? m_pBlockedBy : nullptr;
	FCollisionQueryParams BlockParams;
	BlockParams.AddIgnoredActor(m_pSosed);
	FHitResult BlockHit;
	const FCollisionShape Probe = FCollisionShape::MakeCapsule(FMath::Max(1.0f, Radius - 2.0f), FMath::Max(Radius, HalfHeight - 4.0f));
	if (GetWorld()->SweepSingleByChannel(BlockHit, Start, Start + Forward * (Radius + 70.0f), FQuat::Identity,
		m_pSosed->GetCapsuleComponent()->GetCollisionObjectType(), Probe, BlockParams))
	{
		Blocker = Cast<AFlatActor>(BlockHit.GetActor());
	}
	UE_LOG(LogTemp, Log, TEXT("Neighbor blocked: %s at %s goal=%s"), *GetNameSafe(BlockHit.GetActor() ? BlockHit.GetActor() : Blocker), *Start.ToString(), *m_vGoal.ToString());
	if (Blocker && Blocker->FlatComponent->Type == EFlatType::FT_Physic && Blocker->FlatComponent->Mode == EFlatMode::FM_Free &&
		Blocker->GetPrimitiveComponent() && Blocker->GetPrimitiveComponent()->IsSimulatingPhysics())
	{
		const FVector Push = ((Blocker->GetCenter() - Start).GetSafeNormal2D() + FVector(0.0f, 0.0f, 0.25f)).GetSafeNormal();
		UPrimitiveComponent* Body = Blocker->GetPrimitiveComponent();
		Body->AddImpulse(Push * Body->GetMass() * 300.0f);
		Blocker->SetNoiseDelay(1.0f);
		++m_nRecoveryAttempts;
		m_nState = 2; m_fBuildTime = 0.5f;
		m_pPathFollowing->OnMoveFinished.Remove(m_hPathFinished);
		m_pPathFollowing->AbortMove(TEXT("Pushing a loose obstruction"), m_RequestID, true, true);
		m_hPathFinished = m_pPathFollowing->OnMoveFinished.AddUObject(this, &UBehMoveLow::OnPathFinished);
		return true;
	}
	const float Angles[] = { 60.0f, -60.0f, 90.0f, -90.0f, 135.0f, -135.0f, 180.0f };
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pSosed);
	if (AFlatActor* Item = m_pSosed->GetFlat(ESosedSocket::SS_Hand)) Params.AddIgnoredActor(Item);
	if (AFlatActor* Item = m_pSosed->GetFlat(ESosedSocket::SS_Belt)) Params.AddIgnoredActor(Item);
	const FCollisionShape Shape = FCollisionShape::MakeCapsule(FMath::Max(1.0f, Radius - 2.0f), FMath::Max(Radius, HalfHeight - 4.0f));
	FVector Best;
	float BestScore = MAX_FLT;
	for (float Angle : Angles)
	{
		const FVector Offset = Forward.RotateAngleAxis(Angle, FVector::UpVector) * (Radius * 2.0f + 70.0f);
		FNavLocation Projected;
		if (!Nav->ProjectPointToNavigation(Start + Offset - FVector(0.0f, 0.0f, HalfHeight), Projected,
			FVector(40.0f, 40.0f, 60.0f), Data, m_QueryFilter)) continue;
		const FVector Candidate = Projected.Location + FVector(0.0f, 0.0f, HalfHeight + 2.0f);
		if (FMath::Abs(Candidate.Z - Start.Z) > m_pSosed->GetCharacterMovement()->MaxStepHeight ||
			(Candidate - Start).Size2D() < Radius) continue;
		FHitResult Hit;
		if (GetWorld()->SweepSingleByChannel(Hit, Start, Candidate, FQuat::Identity,
			m_pSosed->GetCapsuleComponent()->GetCollisionObjectType(), Shape, Params)) continue;
		const float Score = (Candidate - m_vGoal).Size2D() + (Candidate - Start).Size2D() * 0.1f;
		if (Score < BestScore) { Best = Candidate; BestScore = Score; }
	}
	{
		AActor* Obstacle = BlockHit.GetActor();
		if (Obstacle && BlockHit.ImpactNormal.Z < 0.3f && !Obstacle->IsA<ALandscapeProxy>() && Obstacle->GetComponentsBoundingBox().GetExtent().GetMax() < 600.0f)
		{
			const FBox Box = Obstacle->GetComponentsBoundingBox().ExpandBy(FVector(Radius + 35.0f, Radius + 35.0f, 0.0f));
			const FVector Corners[4] = { FVector(Box.Min.X, Box.Min.Y, Start.Z), FVector(Box.Min.X, Box.Max.Y, Start.Z), FVector(Box.Max.X, Box.Min.Y, Start.Z), FVector(Box.Max.X, Box.Max.Y, Start.Z) };
			for (const FVector& Corner : Corners)
			{
				FNavLocation Projected;
				if (!Nav->ProjectPointToNavigation(Corner - FVector(0.0f, 0.0f, HalfHeight), Projected, FVector(60.0f, 60.0f, 80.0f), Data, m_QueryFilter)) continue;
				const FVector Candidate = Projected.Location + FVector(0.0f, 0.0f, HalfHeight + 2.0f);
				if (FMath::Abs(Candidate.Z - Start.Z) > m_pSosed->GetCharacterMovement()->MaxStepHeight || (Candidate - Start).Size2D() < Radius) continue;
				FHitResult Hit;
				if (GetWorld()->SweepSingleByChannel(Hit, Start, Candidate, FQuat::Identity, m_pSosed->GetCapsuleComponent()->GetCollisionObjectType(), Shape, Params)) continue;
				const float Score = (Candidate - m_vGoal).Size2D() + (Candidate - Start).Size2D() * 0.1f - 200.0f;
				if (Score < BestScore) { Best = Candidate; BestScore = Score; }
			}
		}
	}
	if (BestScore == MAX_FLT) return false;
	++m_nRecoveryAttempts;
	m_nState = 13;
	m_pPathFollowing->OnMoveFinished.Remove(m_hPathFinished);
	m_pPathFollowing->AbortMove(TEXT("Stepping around an obstruction"), m_RequestID, true, true);
	m_hPathFinished = m_pPathFollowing->OnMoveFinished.AddUObject(this, &UBehMoveLow::OnPathFinished);
	UBehMoveDir* StepAside = CreateBehavior<UBehMoveDir>(this);
	StepAside->FastInit(Best, 360.0f);
	UE_LOG(LogTemp, Log, TEXT("Neighbor recovery: sidestep from %s to %s"), *Start.ToString(), *Best.ToString());
	return true;
}

bool UBehMoveLow::OnHit(AActor* pActor)
{
	if (pActor && pActor == m_pTarget)
	{
		m_eExitCode = SUCCESS_CODE;
		return true;
	}
	return false;
}

bool UBehMoveLow::FindNavPoint(const FVector& vLocation, float fMaxRadius, FVector& vResult)
{
	ANavigationData* pNavData = m_pSosed->GetWorld()->GetNavigationSystem()->GetNavDataForProps(m_pSosed->GetNavAgentPropertiesRef());
	if (!pNavData) return false;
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
	if (m_nState != 3 || m_eExitCode != UNKNOWN_CODE || nQueryID != m_nQueryID)
	{
		return;
	}
	bool bPath = false;
	m_nQueryID = 0;
	if (Result == ENavigationQueryResult::Success && Path.IsValid() && Path->GetPathPoints().Num() > 0)
	{
		float fTolerance = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.1f;
		if (m_pTarget)
		{
			fTolerance += FMath::Max(m_pTarget->GetRootComponent()->Bounds.SphereRadius, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 2.1f);
		}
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
			m_fBuildTime = 0.1f;
		}
		return;
	}
	if (!Path.IsValid() || Path->GetPathPoints().Num() == 0) { m_eExitCode = FAILED_CODE; return; }
	m_nState = 4;
	m_fBestRemainingDistance = MAX_FLT;
	m_RequestID = m_pPathFollowing->RequestMove(Path, nullptr, UPathFollowingComponent::DefaultAcceptanceRadius, false);
	if (!m_RequestID.IsValid()) m_eExitCode = FAILED_CODE;
	m_fStuckTime = 0.0f;
}

void UBehMoveLow::OnMoveBlocked(const FHitResult& Hit)
{
	m_pBlockedBy = Cast<AFlatActor>(Hit.GetActor());
}

void UBehMoveLow::OnPathFinished(FAIRequestID RequestID, EPathFollowingResult::Type Result)
{
	if (m_nState != 4 || m_eExitCode != UNKNOWN_CODE || !m_RequestID.IsEquivalent(RequestID))
	{
		return;
	}
	FVector vLocation = m_pSosed->GetActorLocation();
	if ((Result == EPathFollowingResult::Blocked || Result == EPathFollowingResult::OffPath) && TryRecoverMove()) return;
	if (Result != EPathFollowingResult::Success)
	{
		if (Result != EPathFollowingResult::Aborted)
		{
			if (Result != EPathFollowingResult::Blocked || !m_pBlockedBy)
			{
				if (m_nFilter != 0)
				{
					RotateToNavLink();
					m_eExitCode = FAILED_CODE;
					return;
				}
				m_eExitCode = FAILED_CODE;
				return;
			}
		}
		else if ((m_vGoal - vLocation).Size2D() < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.2f &&
			FMath::Abs(m_vGoal.Z - vLocation.Z) < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.2f)
		{
			Arrived(vLocation);
			return;
		}
		if (m_pBlockedBy)
		{
			m_pSosed->RotateTo(m_pBlockedBy->GetActorLocation());
			m_eExitCode = FAILED_CODE;
			m_pBlockedBy = NULL;
			return;
		}
		if (Result == EPathFollowingResult::Aborted)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		m_eExitCode = FAILED_CODE;
		return;
	}
	Arrived(vLocation);
}

void UBehMoveLow::Arrived(const FVector& vLocation)
{
	m_nState = 5;
	m_pSosed->GetController()->StopMovement();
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
	RotateToNavLink();
	m_eExitCode = FAILED_CODE;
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
	UNavigationSystem* NavSys = pSosed->GetWorld()->GetNavigationSystem();
	return NavSys ? NavSys->GetNavDataForProps(pSosed->GetNavAgentPropertiesRef()) : nullptr;
}
