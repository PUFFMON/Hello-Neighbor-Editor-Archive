// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Elevator.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Floors.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Sosed/NavArea_Elevator.h"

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
	Super::BeginPlay();
	state = ES_NONE;
	door1CloseLocation = Door1Component->GetRelativeTransform().GetLocation();
	door2CloseLocation = Door2Component->GetRelativeTransform().GetLocation();
	doorsAlpha = 1.0f;
	doorsState = EDR_CLOSED;
	CallNow(0);
}

void AElevator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_MOVE && doorsState == EDR_CLOSED && FloorHeights.IsValidIndex(targetFloor))
	{
		const float localSpeed = DeltaTime * 100.0f;
		FVector location = GetActorLocation();
		const float Height = FloorHeights[targetFloor];
		if (FMath::Abs(location.Z - Height) <= localSpeed)
		{
			location.Z = Height;
			SetActorLocation(location);
			curFloor = targetFloor;
			state = ES_NONE;
			OpenDoors();
			if (FloorDoors.IsValidIndex(targetFloor) && FloorDoors[targetFloor])
			{
				FloorDoors[targetFloor]->Open();
			}
		}
		else
		{
			location.Z += FMath::Sign(Height - location.Z) * localSpeed;
			SetActorLocation(location);
		}
	}
	if (doorsState != EDR_CLOSING && doorsState != EDR_OPENING)
	{
		return;
	}
	bool bDone = false;
	if (doorsState == EDR_CLOSING)
	{
		doorsAlpha += DeltaTime;
		if (doorsAlpha >= 1.0f)
		{
			doorsAlpha = 1.0f;
			doorsState = EDR_CLOSED;
			bDone = true;
		}
	}
	else
	{
		doorsAlpha -= DeltaTime;
		if (doorsAlpha <= 0.0f)
		{
			doorsAlpha = 0.0f;
			doorsState = EDR_OPENED;
			bDone = true;
		}
	}
	Door1Component->SetRelativeLocation(door1CloseLocation + Door1OpenDelta * (1.0f - doorsAlpha));
	Door2Component->SetRelativeLocation(door2CloseLocation + Door2OpenDelta * (1.0f - doorsAlpha));
	if (bDone)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

bool AElevator::IsFloored()
{
	return state == ES_NONE;
}

void AElevator::Call(int32 floor)
{
	if (floor != curFloor)
	{
		targetFloor = floor;
		state = ES_MOVE;
		CloseDoors();
		if (FloorDoors.IsValidIndex(curFloor) && FloorDoors[curFloor])
		{
			FloorDoors[curFloor]->Close();
		}
	}
	else if (state == ES_NONE)
	{
		OpenDoors();
		if (FloorDoors.IsValidIndex(curFloor) && FloorDoors[curFloor])
		{
			FloorDoors[curFloor]->Open();
		}
	}
}

void AElevator::CallNow(int32 floor)
{
	curFloor = floor;
	if (FloorHeights.IsValidIndex(floor))
	{
		FVector location = GetActorLocation();
		location.Z = FloorHeights[floor];
		SetActorLocation(location);
	}
}

void AElevator::OpenDoors()
{
	if (doorsState == EDR_CLOSED || doorsState == EDR_CLOSING)
	{
		doorsState = EDR_OPENING;
	}
}

void AElevator::CloseDoors()
{
	if (doorsState == EDR_OPENED || doorsState == EDR_OPENING)
	{
		doorsState = EDR_CLOSING;
	}
}

bool AElevator::IsDoorsClosed()
{
	return doorsState == EDR_CLOSED;
}

bool AElevator::IsDoorsOpened()
{
	return doorsState == EDR_OPENED;
}

FVector AElevator::CastDown(const FVector& location)
{
	FHitResult hit;
	return GetWorld()->LineTraceSingleByChannel(hit, location, location - FVector(0.0f, 0.0f, 300.0f), ECC_PhysicsBody) ? hit.ImpactPoint : location;
}

void AElevator::ElectricityOn()
{
	if (PathProxys.Num() > 0)
	{
		return;
	}
	// One link for every pair of floors.
	const FVector Center = GetPrimitiveComponent()->Bounds.Origin;
	for (int32 i = 0; i < FloorHeights.Num(); ++i)
	{
		for (int32 j = i + 1; j < FloorHeights.Num(); ++j)
		{
			if (!FloorDoors.IsValidIndex(j) || !FloorDoors[i] || !FloorDoors[j])
			{
				continue;
			}
			const FVector Door1 = FloorDoors[i]->GetCenter();
			const FVector Door2 = FloorDoors[j]->GetCenter();
			const FVector delta1 = (Door1 - Center).GetSafeNormal2D();
			const FVector delta2 = (Door2 - Center).GetSafeNormal2D();
			ANavLinkProxy* pPathProxy = GetWorld()->SpawnActor<ANavLinkProxy>();
			pPathProxy->SetActorLocation(FVector(Center.X, Center.Y, FloorHeights[i]));
			pPathProxy->PointLinks[0].Left = CastDown(Door1 + delta1 * 75.0f) - pPathProxy->GetActorLocation();
			pPathProxy->PointLinks[0].Right = CastDown(Door2 + delta2 * 75.0f) - pPathProxy->GetActorLocation();
			pPathProxy->PointLinks[0].SetAreaClass(UNavArea_Elevator::StaticClass());
			PathProxys.Add(pPathProxy);
			UNavigationSystem::UpdateActorInNavOctree(*pPathProxy);
		}
	}
}

void AElevator::ElectricityOff()
{
	for (int32 i = 0; i < PathProxys.Num(); ++i)
	{
		if (PathProxys[i])
		{
			PathProxys[i]->Destroy();
		}
	}
	PathProxys.Empty();
}

bool AElevator::IsMoving()
{
	return state == ES_MOVE;
}

bool AElevator::IsOpening()
{
	return doorsState == EDR_OPENING;
}

bool AElevator::isClosing()
{
	return doorsState == EDR_CLOSING;
}
