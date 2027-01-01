#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "AI/Navigation/RecastNavMesh.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"
#include "Gameplay/Sosed/Behaviors/BehDoor.h"
#include "Gameplay/Sosed/Behaviors/BehElevator.h"
#include "Gameplay/Sosed/Behaviors/BehJump.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAction.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMoveLow.h"

UBehMove::UBehMove()
	: m_pTarget(NULL)
	, m_fTime(0.0f)
	, m_nLastSegment(0)
	, m_nBackSegments(0)
	, m_bNoForced(false)
	, m_bHouseRoute(false)
{
	m_strName = TEXT("BehMove");
	m_eClassType = BEH_MOVE;
}

void UBehMove::OnStart()
{
	ADoor* TargetDoor = Cast<ADoor>(m_pTarget);
	if (TargetDoor && !TargetDoor->CanNeighborUse()) { m_eExitCode = FAILED_CODE; return; }
	for (UBehavior* Parent = m_pParent; Parent; Parent = Parent->m_pParent)
		if (Parent->GetClassType() == BEH_HOUSEWORK) m_bHouseRoute = true;
	if (IsValid(m_pPathFollowing)) m_pPathFollowing->OnMoveSegment.Remove(m_hSegment);
	m_pSosed->ResetAnimation();
	m_nLastSegment = 0;
	m_pMechanic = NULL;
	m_pSwitcher = NULL;
	UPathFollowingComponent* pPathFollowing = NULL;
	m_pSosed->GetController()->InitNavigationControl(pPathFollowing);
	m_pPathFollowing = Cast<USosedPathFollowingComponent>(pPathFollowing);
	if (!m_pPathFollowing) { m_eExitCode = FAILED_CODE; return; }
	m_hSegment = m_pPathFollowing->OnMoveSegment.AddUObject(this, &UBehMove::OnSegment);
	AElevator* pElevator = NULL;
	for (TGameObjectIterator<AElevator> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetPrimitiveComponent()->Bounds.GetBox().IsInside(m_pSosed->GetActorLocation()))
		{
			pElevator = *It;
			break;
		}
	}
	if (!pElevator)
	{
		MoveLow(0);
		return;
	}
	AOutDoors* pNearest = NULL;
	float fNearest = 0.0f;
	for (TGameObjectIterator<AOutDoors> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			float fHeight;
			if (!m_pTarget)
			{
				fHeight = It->GetPrimitiveComponent()->Bounds.GetBox().GetCenter().Z - m_vLocation.Z;
			}
			else
			{
				fHeight = It->GetPrimitiveComponent()->Bounds.GetBox().GetCenter().Z - m_pTarget->GetRootComponent()->Bounds.GetBox().GetCenter().Z;
			}
			if (!pNearest || FMath::Abs(fHeight) < fNearest)
			{
				pNearest = *It;
				fNearest = FMath::Abs(fHeight);
			}
		}
	}
	FVector vDirection = pNearest->GetActorLocation() - pElevator->GetActorLocation();
	vDirection.Z = 0.0f;
	vDirection.Normalize();
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(m_pSosed);
	FVector vStart = pNearest->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() + vDirection * 200.0f;
	if (m_pSosed->GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody, Params))
	{
		CreateBehavior<UBehElevator>(this)->FastInit(Hit.ImpactPoint);
		m_nState = 15;
	}
	else
	{
		check(false);
	}
}

void UBehMove::MoveLow(uint8 nMode)
{
	if (m_bHouseRoute && nMode != 0) { m_eExitCode = FAILED_CODE; return; }
	m_nBackSegments = 0;
	check(m_pSosed->GetBehavior()->GetClassType() != BEH_MOVELOW);
	UBehMoveLow* pBehavior = CreateBehavior<UBehMoveLow>(this);
	switch (nMode)
	{
	case 0:
		m_nState = 6;
		break;
	case 1:
		m_nState = 7;
		break;
	case 2:
		m_nState = 9;
		break;
	case 3:
		m_nState = 8;
		break;
	case 4:
		m_nState = 10;
		break;
	default:
		return;
	}
	if (m_pTarget)
	{
		pBehavior->m_pTarget = m_pTarget;
	}
	else
	{
		pBehavior->m_vLocation = m_vLocation;
	}
	pBehavior->m_bNoForced = m_bNoForced;
	pBehavior->m_nFilter = nMode;
	if (m_bHouseRoute) { pBehavior->m_nFilter = 5; }
}

void UBehMove::OnTick(float DeltaTime)
{
	m_fTime += DeltaTime;
	if (m_fTime > 1.0f)
	{
		m_eExitCode = FAILED_CODE;
	}
}

bool UBehMove::OnHit(AActor* pActor)
{
	ADoor* Door = Cast<ADoor>(pActor);
	const FVector Goal = m_pTarget ? m_pTarget->GetActorLocation() : m_vLocation;
	const bool CrossesDoor = Door && Door->CheckFront(m_pSosed->GetActorLocation()) != Door->CheckFront(Goal);
	if (Door && m_eExitCode == UNKNOWN_CODE && m_nState >= 6 && m_nState <= 10 &&
		Door->CanNeighborUse() && Door->m_fBlockTime <= 0.0f && CrossesDoor)
	{
		m_pDoor = Door;
		m_nState = 54;
		m_pSosed->GetController()->StopMovement();
		InsertBehavior<UBehDoor>(this, this)->m_pDoor = Door;
		return true;
	}
	return false;
}

void UBehMove::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	m_fTime = 0.0f;
	switch (m_nState)
	{
	case 6:
		if (eExitCode != SUCCESS_CODE)
		{
			MoveLow(1);
			return;
		}
		break;
	case 7:
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		break;
	case 8:
		if (eExitCode != SUCCESS_CODE)
		{
			MoveLow(2);
			return;
		}
		break;
	case 9:
		if (eExitCode != SUCCESS_CODE)
		{
			MoveLow(4);
			return;
		}
		break;
	case 10:
		{
			if (m_fYaw < 360.0f && eExitCode == SUCCESS_CODE)
			{
				m_pSosed->SetAngle(m_fYaw);
			}
			ADoor* pDoor = FindDoor(m_pSosed->GetActorLocation());
			if (pDoor)
			{
				m_pSosed->GetController()->StopMovement();
				m_pDoor = pDoor;
				InsertBehavior<UBehDoor>(this, this)->m_pDoor = m_pDoor;
				m_nState = 54;
				return;
			}
			m_eExitCode = FAILED_CODE;
		}
		return;
	case 11:
		if (eExitCode == SUCCESS_CODE)
		{
			TakeSwitcher();
			TakeSwitcher();
			return;
		}
		if (!m_pSwitcher)
		{
			return;
		}
		if (m_Switchers.FindNode(m_pSwitcher))
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		{
			m_Switchers.AddHead(m_pSwitcher);
			UBehMoveLow* pBehavior = CreateBehavior<UBehMoveLow>(this);
			pBehavior->m_pTarget = m_pSwitcher;
			pBehavior->m_nFilter = 1;
			pBehavior->m_bNoForced = m_bNoForced;
			m_nState = 12;
		}
		return;
	case 12:
		if (eExitCode == SUCCESS_CODE)
		{
			TakeSwitcher();
			return;
		}
		m_eExitCode = FAILED_CODE;
		return;
	case 47:
		m_pSosed->Jump();
		m_pSosed->SetSpeed(m_pSosed->m_eAttackSpeed);
		m_pSosed->ResetAnimation();
		m_eExitCode = FAILED_CODE;
		MoveLow(0);
		return;
	case 13:
	case 14:
	case 15:
		MoveLow(0);
		return;
	case 54:
		if (eExitCode == SUCCESS_CODE && !m_pTarget &&
			(m_pSosed->GetActorLocation() - m_vLocation).Size2D() < 10.0f &&
			FMath::Abs(m_pSosed->GetActorLocation().Z - m_vLocation.Z) <= m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 10.0f)
		{
			m_pDoor = nullptr;
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		if (eExitCode == FAILED_CODE)
		{
			const bool bChase = m_pSosed->GetState() == ENeighborState::NS_ATTACK || m_pSosed->GetState() == ENeighborState::NS_HUNT;
			if (bChase && !m_pDoor->IsLock() && m_pDoor->CanNeighborUse()) { m_pDoor->SetDoorState(EDoorState::DS_OPENING, m_pSosed, 0.0f); m_pDoor->SetBlockTime(1.0f); m_pDoor = NULL; MoveLow(0); return; }
			m_pDoor->SetBlockTime(bChase ? 3.0f : 8.0f);
			if (m_pDoor->IsLock())
			{
				m_pDoor = NULL;
				m_eExitCode = FAILED_CODE;
				return;
			}
		}
		m_pDoor = NULL;
		MoveLow(0);
		return;
	default:
		return;
	}
	if (m_fYaw < 360.0f)
	{
		m_pSosed->SetAngle(m_fYaw);
	}
	m_eExitCode = SUCCESS_CODE;
}

void UBehMove::OnDestroy()
{
	if (m_pPathFollowing)
	{
		m_pPathFollowing->OnMoveSegment.Remove(m_hSegment);
	}
	m_pSosed->GetController()->StopMovement();
	if (m_pSosed->GetState() == ENeighborState::NS_ATTACK)
	{
		m_pSosed->RotateTo(GetHuman()->GetActorLocation());
	}
	if (m_eExitCode == FAILED_CODE)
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
				if (pChair && pChair->Door)
				{
					pChair->Door->SetBlockChair(nullptr);
				}
				const FVector vDirection = pObject->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() + FVector(0.1f, 0.0f, 1.0f);
				pObject->GetPrimitiveComponent()->SetPhysicsLinearVelocity(vDirection.GetSafeNormal() * 1000.0f);
				pObject->SetNoiseDelay(5.0f);
			}
		}
	}
}

void UBehMove::SetTarget(AActor* pTarget)
{
	if (m_pTarget == pTarget) return;
	m_pTarget = pTarget;
	if (m_bStarted)
	{
		m_pSosed->CutBehaviors(this);
		m_bStarted = false;
	}
}

void UBehMove::OnSegment(int32 index, FNavPathSharedPtr& Path)
{
	if (m_eExitCode != UNKNOWN_CODE || !Path.IsValid())
	{
		return;
	}
	if (index < m_nLastSegment && ++m_nBackSegments > 7)
	{
		m_nBackSegments = 0;
		m_nLastSegment = index;
		m_pSosed->GetController()->StopMovement();
		return;
	}
	TArray<FNavPathPoint>& PathPoint = Path->GetPathPoints();
	int32 nSize = PathPoint.Num();
	if (!PathPoint.IsValidIndex(index)) return;
	m_nLastSegment = index;
	if (m_nState != 15 && (FNavMeshNodeFlags(PathPoint[index].Flags).AreaFlags & (1 << ENavAreaFlag::Elevator)))
	{
		check(index + 1 < nSize);
		FVector vNext = PathPoint[index + 1].Location;
		m_pSosed->GetController()->StopMovement();
		CreateBehavior<UBehElevator>(this)->FastInit(vNext);
		m_nState = 15;
		return;
	}
	if (m_nState != 14 && ((FNavMeshNodeFlags(PathPoint[index].Flags).AreaFlags & (1 << ENavAreaFlag::Window)) || (FNavMeshNodeFlags(PathPoint[index].Flags).AreaFlags & (1 << ENavAreaFlag::WindowLong))))
	{
		check(index + 1 < nSize);
		FVector vNext = PathPoint[index + 1].Location;
		m_pSosed->GetController()->StopMovement();
		InsertBehavior<UBehJump>(this, this)->FastInit(vNext);
		m_nState = 14;
		return;
	}
	if ((m_nState >= 6 && m_nState <= 10) || m_nState == 12)
	{
		const uint16 nFlags = FNavMeshNodeFlags(PathPoint[index].Flags).AreaFlags;
		if ((nFlags & (1 << ENavAreaFlag::Door)) || (nFlags & (1 << ENavAreaFlag::DoorWithChair)) || (nFlags & (1 << ENavAreaFlag::DoorWithBucket)))
		{
			TArray<ADoor*> Doors;
			if (DetectDoors(Doors, PathPoint[index].Location))
			{
				m_pSosed->GetController()->StopMovement();
				m_pDoor = Doors[0];
				InsertBehavior<UBehDoor>(this, this)->m_pDoor = m_pDoor;
				m_nState = 54;
				return;
			}
		}
		int32 nEnd = FMath::Min(index + 3, nSize);
		for (int32 i = index; i < nEnd; i++)
		{
			TArray<AMechanic*> Mechanics;
			if ((FNavMeshNodeFlags(PathPoint[i].Flags).AreaFlags & (1 << ENavAreaFlag::Mechanic)) && DetectMechanics(Mechanics, PathPoint[i].Location))
			{
				m_pSosed->GetController()->StopMovement();
				m_pMechanic = Mechanics[0];
				m_pSwitcher = FindActivator(m_pMechanic);
				if (!m_pSwitcher)
				{
					m_eExitCode = FAILED_CODE;
				}
				else
				{
					if (m_pSosed->GetBehavior()->GetClassType() == BEH_MOVELOW)
					{
						m_pSosed->PopBehavior(true);
					}
					UBehMoveLow* pBehavior = CreateBehavior<UBehMoveLow>(this);
					pBehavior->m_pTarget = m_pSwitcher;
					pBehavior->m_nFilter = 0;
					pBehavior->m_bNoForced = m_bNoForced;
					m_nState = 11;
				}
				return;
			}
		}
	}
}

void UBehMove::TakeSwitcher()
{
	if (m_pSwitcher)
	{
		CreateBehavior<UBehAction>(this)->FastInit(m_pSwitcher, m_pMechanic);
		m_nState = 13;
		m_pMechanic = NULL;
		m_pSwitcher = NULL;
	}
}

bool UBehMove::DetectDoors(TArray<ADoor*>& Doors, const FVector& Location)
{
	TArray<FOverlapResult> Overlaps;
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, Location, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(80.0f), FCollisionQueryParams::DefaultQueryParam);
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		ADoor* pDoor = Cast<ADoor>(Overlaps[i].GetActor());
		if (pDoor && pDoor->CanNeighborUse() && pDoor->GetDoorState() != EDoorState::DS_OPEN && pDoor->m_fBlockTime <= 0.0f)
		{
			Doors.AddUnique(pDoor);
		}
	}
	Doors.Sort([&Location](const ADoor& A, const ADoor& B) { return (Location - A.GetActorLocation()).Size() < (Location - B.GetActorLocation()).Size(); });
	return Doors.Num() > 0;
}

ADoor* UBehMove::FindDoor(const FVector& Location)
{
	TArray<FOverlapResult> Overlaps;
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, Location, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(80.0f), FCollisionQueryParams::DefaultQueryParam);
	TArray<ADoor*> Doors;
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		ADoor* pDoor = Cast<ADoor>(Overlaps[i].GetActor());
		if (pDoor && pDoor->CanNeighborUse() && pDoor->m_fBlockTime <= 0.0f)
		{
			Doors.AddUnique(pDoor);
		}
	}
	Doors.Sort([&Location](const ADoor& A, const ADoor& B) { return (Location - A.GetActorLocation()).Size() < (Location - B.GetActorLocation()).Size(); });
	return Doors.Num() > 0 ? Doors[0] : NULL;
}

bool UBehMove::DetectMechanics(TArray<AMechanic*>& Mechanics, const FVector& Location)
{
	TArray<FOverlapResult> Overlaps;
	m_pSosed->GetWorld()->OverlapMultiByChannel(Overlaps, Location, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(80.0f), FCollisionQueryParams::DefaultQueryParam);
	for (int32 i = 0; i < Overlaps.Num(); i++)
	{
		if (Overlaps[i].GetActor())
		{
			AMechanic* pMechanic = Cast<AMechanic>(Overlaps[i].GetActor());
			if (pMechanic && !pMechanic->IsOpen())
			{
				Mechanics.Add(pMechanic);
			}
		}
	}
	return Mechanics.Num() > 0;
}

ASwitcher* UBehMove::FindActivator(AFlatActor* pActor)
{
	UElectricComponent* pElectric = pActor->GetElectricComponent();
	if (pElectric)
	{
		ASwitcher* pSwitcher = Cast<ASwitcher>(pElectric->GetOwner());
		if (pSwitcher && pSwitcher->GetElectricComponent()->IsGenerator())
		{
			if (pSwitcher->HasElectricity())
			{
				return NULL;
			}
			return pSwitcher;
		}
		for (int32 i = 0; i < pElectric->m_ConnectTo.Num(); i++)
		{
			if (pElectric->m_ConnectTo[i])
			{
				pSwitcher = FindActivator(pElectric->m_ConnectTo[i]);
				if (pSwitcher)
				{
					return pSwitcher;
				}
			}
		}
	}
	return NULL;
}
