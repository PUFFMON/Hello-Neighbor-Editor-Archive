// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Framework/Util.h"
#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"
#include "AI/Navigation/RecastNavMesh.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/NavAreaHelper.h"
#include "Gameplay/Sosed/NavQueryFilterDynamic.h"
#include "Gameplay/Sosed/NavQueryFilterDynamicBlock.h"
#include "Gameplay/Sosed/NavQueryFilterDynamicTraps.h"
#include "Gameplay/Sosed/NavQueryFilterStatic.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/BehDoor.h"
#include "Gameplay/Sosed/Behaviors/Base/BehJump.h"
#include "Gameplay/Sosed/Behaviors/Base/BehPushActor.h"

static bool HasArea(const FNavPathPoint& Point, ENavAreaFlag eArea)
{
	return (FNavMeshNodeFlags(Point.Flags).AreaFlags & (1 << (int32)eArea)) != 0;
}

UBehMove::UBehMove()
{
	m_pTargetActor = nullptr;
	m_fTimerSleep = 0.0f;
	m_pPathFollowingComponent = nullptr;
	m_pDoor = nullptr;
	m_nNextSegment = 0;
	m_nCountTry = 1;
	SetDebugName(TEXT("BehMove"));
	m_eClassType = EBehaviorClassType::BEH_MOVE;
	if (m_pSosed)
	{
		UPathFollowingComponent* pPathFollowing = nullptr;
		m_pSosed->GetController()->InitNavigationControl(pPathFollowing);
		m_pPathFollowingComponent = Cast<USosedPathFollowingComponent>(pPathFollowing);
		m_DelegateHandle = m_pPathFollowingComponent->OnSetMoveSegment.AddUObject(this, &UBehMove::OnSetMoveSegment);
		m_HandleMoveFinished = m_pPathFollowingComponent->OnRequestFinished.AddUObject(this, &UBehMove::OnMoveFinished);
		m_DelegateHandleBlock = m_pPathFollowingComponent->OnMoveBlock.AddUObject(this, &UBehMove::OnMoveBlock);
	}
}

UBehMove* UBehMove::FastInit(const FVector& _location, float _rotationYaw)
{
	m_vLocation = _location;
	m_RotationYaw = _rotationYaw;
	return this;
}

UBehMove* UBehMove::FastInit2(AActor* _pTarget, float _rotationYaw)
{
	m_pTargetActor = _pTarget;
	m_RotationYaw = _rotationYaw;
	return this;
}

void UBehMove::Initialize(AActor* pTarget)
{
	m_pTargetActor = pTarget;
	m_RotationYaw = 360.0f;
}

void UBehMove::OnStart()
{
	m_pSosed->ResetAnims();
	m_nNextSegment = 0;
	if (m_pTargetActor)
	{
		AFlatActor* pFlatActor = Cast<AFlatActor>(m_pTargetActor);
		if (!pFlatActor)
		{
			m_vLocation = m_pTargetActor->GetActorLocation();
		}
		else if (pFlatActor->FlatComponent->SosedPoints.Num() == 0)
		{
			m_vLocation = pFlatActor->GetCenter();
		}
		else
		{
			m_vLocation = pFlatActor->FlatComponent->CalcSonLocation(m_pSosed);
		}
	}
	m_bFindEndPont = FindEndPoint();
	SetState(EBehaviorState::BS_SEARCH);
}

bool UBehMove::FindEndPoint()
{
	const float fRadius = m_pTargetActor ? FMath::Max(120.0f, m_pTargetActor->GetRootComponent()->Bounds.SphereRadius) : 120.0f;
	if (FindPoint(m_vLocation, fRadius, m_vOptimalPoint))
	{
		return true;
	}
	m_vOptimalPoint = m_vLocation;
	return false;
}

void UBehMove::OnTick(float DeltaTime)
{
	if (m_eState != EBehaviorState::BS_SEARCH)
	{
		return;
	}
	noMoveTime += DeltaTime;
	if (noMoveTime > 7.0f)
	{
		noMoveTime = 0.0f;
		m_pSosed->Jump();
		m_pSosed->AddMovementInput(m_pSosed->GetActorForwardVector());
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
	m_fWaitNewTry -= DeltaTime;
	if (m_fWaitNewTry > 0.0f)
	{
		return;
	}
	UNavigationSystem::IsNavigationBeingBuilt(m_pSosed->GetWorld());
	if (!m_bFindEndPont)
	{
		m_bFindEndPont = FindEndPoint();
		if (!m_bFindEndPont)
		{
			return;
		}
	}
	UNavigationSystem* pNavSystem = m_pSosed->GetWorld()->GetNavigationSystem();
	ANavigationData* pNavData = pNavSystem->GetNavDataForProps(m_pSosed->GetNavAgentPropertiesRef());
	if (m_eQueryFilter == EQueryFilterMode::Improvisation)
	{
		// no good way was found: walks the last path that came close
		SetState(EBehaviorState::BS_MOVING_IMPROVISATION);
		m_RequestID = m_pPathFollowingComponent->RequestMove(FAIMoveRequest(m_vOptimalPoint), m_Path);
		noMoveTime = 0.0f;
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
		m_Path = Result.Path;
		if (Result.Result == ENavigationQueryResult::Success)
		{
			const float fRadius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
			float fTolerance = fRadius * 1.1f;
			if (m_pTargetActor)
			{
				fTolerance += FMath::Max(m_pTargetActor->GetRootComponent()->Bounds.SphereRadius, fRadius * 2.1f);
			}
			const FNavPathPoint& Last = Result.Path->GetPathPoints().Last();
			if ((Last.Location - m_vOptimalPoint).Size2D() < fTolerance &&
				FMath::Abs(m_vOptimalPoint.Z - Last.Location.Z) <= m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.5f &&
				!IsIntersectWalls(m_vOptimalPoint, Last.Location))
			{
				SetState(EBehaviorState::BS_MOVING);
				m_RequestID = m_pPathFollowingComponent->RequestMove(FAIMoveRequest(m_vOptimalPoint), m_Path);
				noMoveTime = 0.0f;
				return;
			}
		}
	}
	m_nCountTry++;
	if (m_nCountTry > 3)
	{
		m_eQueryFilter = EQueryFilterMode::Improvisation;
	}
	else
	{
		m_fWaitNewTry = 0.3f;
	}
}

void UBehMove::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	m_fTimerSleep = 0.0f;
	switch (m_eState)
	{
	case EBehaviorState::BS_MOVING_IMPROVISATION:
	{
		if (m_RotationYaw < 360.0f && eExitCode == EBehaviorExitCode::CODE_OK)
		{
			m_pSosed->SetActorRotationYaw(m_RotationYaw);
		}
		ADoor* pDoor = GetDoorInArea(m_pSosed->GetActorLocation());
		if (pDoor && !pDoor->IsOpen())
		{
			m_pSosed->GetController()->StopMovement();
			m_pDoor = pDoor;
			InsertBehavior<UBehDoor>(this, this)->Initialize(m_pDoor);
			SetState(EBehaviorState::BS_DOOR);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	}
	case EBehaviorState::BS_WAIT_ACTION:
	case EBehaviorState::BS_WINDOW:
		SetState(EBehaviorState::BS_SEARCH);
		break;
	case EBehaviorState::BS_IN_TRAP:
		m_pSosed->Jump();
		m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
		m_pSosed->ResetAnims();
		Finish(EBehaviorExitCode::CODE_FAILED);
		m_nCountBreakPath = 0;
		break;
	case EBehaviorState::BS_DOOR:
		if (eExitCode == EBehaviorExitCode::CODE_FAILED)
		{
			m_pDoor->SetTimeBlock(30.0f);
			if (m_pDoor->IsLock())
			{
				m_pDoor = nullptr;
				Finish(EBehaviorExitCode::CODE_FAILED);
				return;
			}
		}
		else
		{
			m_pPathFollowingComponent->ResumeMove(m_RequestID);
		}
		m_pDoor = nullptr;
		SetState(EBehaviorState::BS_MOVING);
		break;
	default:
		break;
	}
}

void UBehMove::OnDestroy()
{
	if (m_pPathFollowingComponent)
	{
		m_pPathFollowingComponent->OnSetMoveSegment.Remove(m_DelegateHandle);
	}
	m_pSosed->GetController()->StopMovement();
	if (m_pSosed->GetState() == ENeighborState::NS_ATTACK)
	{
		m_pSosed->RotationToPoint(m_pHuman->GetActorLocation());
	}
	if (m_eExitCode == EBehaviorExitCode::CODE_FAILED)
	{
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(m_pSosed);
		const FVector vStart = m_pSosed->GetActorLocation();
		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, FVector(vStart.X, vStart.Y, vStart.Z - 300.0f), ECC_PhysicsBody, Params))
		{
			AFlatActor* pObject = Cast<AFlatActor>(Hit.GetActor());
			if (pObject && Hit.GetComponent()->Mobility == EComponentMobility::Movable)
			{
				AChair* pChair = Cast<AChair>(pObject);
				if (pChair && pChair->IsBlockDoor())
				{
					pChair->IsBlockDoor()->BlockChair(nullptr);
				}
				const FVector vDirection = pObject->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() + FVector(0.1f, 0.0f, 1.0f);
				pObject->GetPrimitiveComponent()->SetPhysicsLinearVelocity(vDirection.GetSafeNormal() * 1000.0f);
				pObject->SetTimeIgnoreNeighborn(5.0f);
			}
		}
	}
}

bool UBehMove::OnHitObject(const AActor* pObject)
{
	return true;
}

void UBehMove::OnSetMoveSegment(int32 index, const FNavPathSharedPtr& path)
{
	if (m_eExitCode != EBehaviorExitCode::UNKNOWN_CODE || !path.IsValid())
	{
		return;
	}
	m_nNextSegment = index;
	const TArray<FNavPathPoint>& Points = path->GetPathPoints();
	if (m_eState != EBehaviorState::BS_WINDOW && (HasArea(Points[index], ENavAreaFlag::Window) || HasArea(Points[index], ENavAreaFlag::WindowLong)))
	{
		m_pSosed->GetController()->StopMovement();
		InsertBehavior<UBehJump>(this, this)->FastInit(Points[index + 1].Location);
		SetState(EBehaviorState::BS_WINDOW);
		return;
	}
	if (m_eState != EBehaviorState::BS_MOVING && m_eState != EBehaviorState::BS_MOVING_IMPROVISATION && m_eState != EBehaviorState::BS_TRY_TARGET_DYNAMIC)
	{
		return;
	}
	if (HasArea(Points[index], ENavAreaFlag::Jump))
	{
		m_pSosed->Jump();
	}
	if (HasArea(Points[index], ENavAreaFlag::Door) || HasArea(Points[index], ENavAreaFlag::DoorWithChair) || HasArea(Points[index], ENavAreaFlag::DoorWithBucket))
	{
		TArray<ADoor*> Doors;
		if (DetectClosedDoors(Doors, Points[index].Location))
		{
			m_pPathFollowingComponent->PauseMove(m_RequestID, EPathFollowingVelocityMode::Reset);
			m_pDoor = Doors[0];
			InsertBehavior<UBehDoor>(this, this)->Initialize(m_pDoor);
			SetState(EBehaviorState::BS_DOOR);
		}
	}
}

void UBehMove::OnMoveBlock(const FHitResult& BlockingImpact)
{
	AFlatActor* pActor = Cast<AFlatActor>(BlockingImpact.GetActor());
	if (pActor && pActor->GetRootComponent() && pActor->GetRootComponent()->Mobility == EComponentMobility::Movable)
	{
		m_pBlockActor = pActor;
	}
}

void UBehMove::OnMoveFinished(FAIRequestID requestId, const FPathFollowingResult& result)
{
	if (m_eExitCode != EBehaviorExitCode::UNKNOWN_CODE)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_DOOR)
	{
		m_RequestID = m_pPathFollowingComponent->RequestMove(FAIMoveRequest(m_vOptimalPoint), m_Path);
		SetState(EBehaviorState::BS_MOVING);
		return;
	}
	if (!m_RequestID.IsEquivalent(requestId))
	{
		return;
	}
	const FVector vLocation = m_pSosed->GetActorLocation();
	// stopped next to the place also counts as arrived
	const bool bNear = result.Code == EPathFollowingResult::Aborted &&
		(m_vOptimalPoint - vLocation).Size2D() < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.2f &&
		FMath::Abs(m_vOptimalPoint.Z - vLocation.Z) < m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.2f;
	if (result.IsSuccess() || bNear)
	{
		m_pSosed->GetController()->StopMovement();
		Finish(m_eQueryFilter == EQueryFilterMode::Improvisation ? EBehaviorExitCode::CODE_FAILED : EBehaviorExitCode::CODE_OK);
	}
	else if (result.Code == EPathFollowingResult::Blocked && m_pBlockActor)
	{
		m_pSosed->RotationToPoint(m_pBlockActor->GetActorLocation());
		SetState(EBehaviorState::BS_WAIT_ACTION);
		CreateBehavior<UBehPushActor>(this)->Initialize(m_pBlockActor);
		m_pBlockActor = nullptr;
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

bool UBehMove::DetectClosedDoors(TArray<ADoor*>& Doors, const FVector& Location)
{
	TArray<FOverlapResult> Overlaps;
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, Location, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(80.0f), FCollisionQueryParams::DefaultQueryParam);
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		ADoor* pDoor = Cast<ADoor>(Overlaps[i].GetActor());
		if (pDoor && pDoor->GetDoorState() != EDoorState::DS_OPEN && !pDoor->IsBlockByTime())
		{
			Doors.AddUnique(pDoor);
		}
	}
	Doors.Sort([&Location](const ADoor& A, const ADoor& B) { return (Location - A.GetActorLocation()).Size() < (Location - B.GetActorLocation()).Size(); });
	return Doors.Num() > 0;
}

ADoor* UBehMove::GetDoorInArea(const FVector& Location)
{
	TArray<FOverlapResult> Overlaps;
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, Location, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(80.0f), FCollisionQueryParams::DefaultQueryParam);
	TArray<ADoor*> Doors;
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		ADoor* pDoor = Cast<ADoor>(Overlaps[i].GetActor());
		if (pDoor && !pDoor->IsBlockByTime())
		{
			Doors.AddUnique(pDoor);
		}
	}
	Doors.Sort([&Location](const ADoor& A, const ADoor& B) { return (Location - A.GetActorLocation()).Size() < (Location - B.GetActorLocation()).Size(); });
	return Doors.Num() > 0 ? Doors[0] : nullptr;
}

bool UBehMove::FindPoint(const FVector& vLocation, float fMaxRadius, FVector& vResult)
{
	ANavigationData* pNavData = m_pSosed->GetWorld()->GetNavigationSystem()->GetNavDataForProps(m_pSosed->GetNavAgentPropertiesRef());
	TArray<FVector> Points;
	float fRadius = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
	FNavLocation NavLocation;
	if (m_pSosed->GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(vLocation, NavLocation, FVector::ZeroVector, pNavData))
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
				if (m_pSosed->GetWorld()->GetNavigationSystem()->ProjectPointToNavigation(vProjected, NavLocation, FVector::ZeroVector, pNavData))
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

bool UBehMove::IsIntersectWalls(const FVector& vFrom, const FVector& vTo)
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

FSharedConstNavQueryFilter UBehMove::CreatePathFilter(EQueryFilterMode eFilter)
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

// The game never calls the next three.

void UBehMove::Move(EQueryFilterMode eFilter)
{
	m_eQueryFilter = eFilter;
	SetState(EBehaviorState::BS_SEARCH);
}

void UBehMove::IgnoreMoveForced()
{
}

void UBehMove::RotateInNavLinkProxy()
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
