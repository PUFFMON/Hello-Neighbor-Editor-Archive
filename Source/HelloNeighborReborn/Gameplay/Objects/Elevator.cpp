#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Elevator.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"
#include "Gameplay/Sosed/Navigation/NavArea_Elevator.h"
#include "Gameplay/Objects/Floors.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AElevator::AElevator()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Door1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door1Component"));
	Door1Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Door1Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Door1Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Door2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door2Component"));
	Door2Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Door2Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Door2Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AElevator::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_vDoor1Start = Door1Component->GetRelativeTransform().GetLocation();
	m_vDoor2Start = Door2Component->GetRelativeTransform().GetLocation();
	m_fDoorProgress = 1.0f;
	m_nDoorState = 1;
	CallInstantly(0);
}

void AElevator::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	// moving (doors closed)
	if (m_nArrived == 0 && m_nDoorState == 1)
	{
		FVector Location = GetActorLocation();
		float fStep = DeltaSeconds * 100.0f;
		if (fStep < FMath::Abs(Location.Z - FloorHeights[m_nTargetFloor]))
		{
			SetActorLocation(Location + FVector(0.0f, 0.0f, copysignf(1.0f, FloorHeights[m_nTargetFloor] - Location.Z)) * fStep);
		}
		else
		{
			SetActorLocation(FVector(Location.X, Location.Y, FloorHeights[m_nTargetFloor]));
			m_nFloor = m_nTargetFloor;
			m_nArrived = 1;
			if (m_nDoorState == 1 || m_nDoorState == 3)
			{
				m_nDoorState = 2;
			}
			if (FloorDoors[m_nFloor]->m_nState == 1 || FloorDoors[m_nFloor]->m_nState == 3)
			{
				FloorDoors[m_nFloor]->m_nState = 2;
			}
		}
	}
	// the doors
	if (m_nDoorState == 3)
	{
		m_fDoorProgress += DeltaSeconds;
		if (m_fDoorProgress < 1.0f)
		{
			Door1Component->SetRelativeLocation(FMath::Lerp(m_vDoor1Start + Door1OpenDelta, m_vDoor1Start, m_fDoorProgress));
			Door2Component->SetRelativeLocation(FMath::Lerp(m_vDoor2Start + Door2OpenDelta, m_vDoor2Start, m_fDoorProgress));
			return;
		}
		m_fDoorProgress = 1.0f;
		m_nDoorState = 1;
		Door1Component->SetRelativeLocation(m_vDoor1Start);
		Door2Component->SetRelativeLocation(m_vDoor2Start);
	}
	else if (m_nDoorState == 2)
	{
		m_fDoorProgress -= DeltaSeconds;
		if (m_fDoorProgress > 0.0f)
		{
			Door1Component->SetRelativeLocation(FMath::Lerp(m_vDoor1Start + Door1OpenDelta, m_vDoor1Start, m_fDoorProgress));
			Door2Component->SetRelativeLocation(FMath::Lerp(m_vDoor2Start + Door2OpenDelta, m_vDoor2Start, m_fDoorProgress));
			return;
		}
		m_fDoorProgress = 0.0f;
		m_nDoorState = 0;
		Door1Component->SetRelativeLocation(m_vDoor1Start + Door1OpenDelta);
		Door2Component->SetRelativeLocation(m_vDoor2Start + Door2OpenDelta);
	}
	else
	{
		return;
	}
	UNavigationSystem::UpdateActorInNavOctree(*this);
}

void AElevator::Call(int32 NewFloor)
{
	if (NewFloor == m_nFloor)
	{
		if (m_nArrived == 1)
		{
			if (m_nDoorState == 1 || m_nDoorState == 3)
			{
				m_nDoorState = 2;
			}
			if (FloorDoors[m_nFloor]->m_nState == 1 || FloorDoors[m_nFloor]->m_nState == 3)
			{
				FloorDoors[m_nFloor]->m_nState = 2;
			}
		}
	}
	else
	{
		m_nTargetFloor = NewFloor;
		m_nArrived = 0;
		if (m_nDoorState == 0 || m_nDoorState == 2)
		{
			m_nDoorState = 3;
		}
		if (FloorDoors[m_nFloor]->m_nState == 0 || FloorDoors[m_nFloor]->m_nState == 2)
		{
			FloorDoors[m_nFloor]->m_nState = 3;
		}
	}
}

void AElevator::CallInstantly(int32 NewFloor)
{
	m_nFloor = NewFloor;
	SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, FloorHeights[NewFloor]));
	m_nArrived = 1;
}

bool AElevator::IsFinished()
{
	return m_nArrived == 1;
}

bool AElevator::IsMoving()
{
	return m_nArrived == 0;
}

void AElevator::FillNavLinks()
{
	if (m_NavLinks.Num() < 1)
	{
		for (int32 i = 0; i < FloorHeights.Num(); i++)
		{
			for (int32 j = i + 1; j < FloorHeights.Num(); j++)
			{
				const FVector vCenter = GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
				const FVector vDoor1 = FloorDoors[i]->GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
				const FVector vDoor2 = FloorDoors[j]->GetPrimitiveComponent()->Bounds.GetBox().GetCenter();
				FVector vDir1 = vDoor1 - vCenter;
				vDir1.Z = 0.0f;
				vDir1.Normalize();
				FVector vDir2 = vDoor2 - vCenter;
				vDir2.Z = 0.0f;
				vDir2.Normalize();
				// a link in the elevator at the first floor's height
				ANavLinkProxy* pLink = GetWorld()->SpawnActor<ANavLinkProxy>();
				pLink->SetActorLocation(FVector(vCenter.X, vCenter.Y, FloorHeights[i]));
				// its ends: the floor (300 down at most) 75 out of each floor's doors
				const FVector vLink1 = pLink->GetActorLocation();
				FVector vLeft = vDoor1 + vDir1 * 75.0f;
				FHitResult Hit1;
				if (GetWorld()->LineTraceSingleByChannel(Hit1, vLeft, vLeft - FVector(0.0f, 0.0f, 300.0f), ECC_PhysicsBody))
				{
					vLeft = Hit1.ImpactPoint;
				}
				pLink->PointLinks[0].Left = vLeft - vLink1;
				const FVector vLink2 = pLink->GetActorLocation();
				FVector vRight = vDoor2 + vDir2 * 75.0f;
				FHitResult Hit2;
				if (GetWorld()->LineTraceSingleByChannel(Hit2, vRight, vRight - FVector(0.0f, 0.0f, 300.0f), ECC_PhysicsBody))
				{
					vRight = Hit2.ImpactPoint;
				}
				pLink->PointLinks[0].Right = vRight - vLink2;
				pLink->PointLinks[0].AreaClass = UNavArea_Elevator::StaticClass();
				m_NavLinks.Add(pLink);
				GetWorld()->GetNavigationSystem()->OnActorRegistered(m_NavLinks.Last());
			}
		}
	}
}

void AElevator::EmptyNavLinks()
{
	for (int32 i = 0; i < m_NavLinks.Num(); i++)
	{
		m_NavLinks[i]->Destroy();
	}
	m_NavLinks.SetNum(0);
}