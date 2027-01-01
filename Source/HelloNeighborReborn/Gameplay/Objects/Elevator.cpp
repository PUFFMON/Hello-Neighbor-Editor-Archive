// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "AI/Navigation/NavigationSystem.h"

AElevator::AElevator()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Door1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door1Component"));
	Door1Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Door1Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Door1Component->AttachTo(StaticMeshComponent);

	Door2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door2Component"));
	Door2Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Door2Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Door2Component->AttachTo(StaticMeshComponent);
	FlatComponent->Type = EFlatType::FT_Movable;

	ElectricComponent->OnSetOn.BindUObject(this, &AElevator::OnSetOn);
	ElectricComponent->OnSetOff.BindUObject(this, &AElevator::OnSetOff);
}

void AElevator::BeginPlay()
{
	Super::BeginPlay();

	SpawnNavLinks();
	Door1Start = Door1Component->GetRelativeTransform().GetLocation();
	Door2Start = Door2Component->GetRelativeTransform().GetLocation();
	DoorBlend = 1.0f;
	DoorState = ED_Closed;
}

void AElevator::SpawnNavLinks()
{
	// One link for every pair of floors, from in front of one door to in front of the other
	const FVector Center = GetRootPrimitive()->Bounds.Origin;
	const int32 Count = FMath::Min(FloorDoors.Num(), FloorHeights.Num());
	for (int32 i = 0; i < Count; ++i)
	{
		for (int32 j = i + 1; j < Count; ++j)
		{
			ANavLinkProxy* Link = GetWorld()->SpawnActor<ANavLinkProxy>(FVector(Center.X, Center.Y, FloorHeights[i]), FRotator::ZeroRotator);
			FVector Points[2];
			for (int32 k = 0; k < 2; ++k)
			{
				const FVector Door = FloorDoors[k == 0 ? i : j]->GetRootPrimitive()->Bounds.Origin;
				const FVector Start = Door + (Door - Center).GetSafeNormal2D() * 75.0f;
				const FVector End = Start - FVector(0.0f, 0.0f, 300.0f);
				FHitResult Hit;
				Points[k] = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_PhysicsBody) ? Hit.Location : End;
			}
			Link->PointLinks[0].Left = Points[0] - Link->GetActorLocation();
			Link->PointLinks[0].Right = Points[1] - Link->GetActorLocation();
			Link->PointLinks[0].AreaClass = UNavArea_Elevator::StaticClass();
			NavLinks.Add(Link);
			UNavigationSystem::UpdateNavOctree(Link);
		}
	}
}

void AElevator::MoveTo(int32 Floor)
{
	if (Floor == CurrentFloor)
	{
		// Already there: only open the doors again
		if (DoorState == ED_Closed || DoorState == ED_Closing)
		{
			DoorState = ED_Opening;
		}
		FloorDoors[CurrentFloor]->Open();
		return;
	}

	bArrived = 0;
	TargetFloor = Floor;
	if (DoorState == ED_Open || DoorState == ED_Opening)
	{
		DoorState = ED_Closing;
	}
	FloorDoors[CurrentFloor]->Close();
}

void AElevator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bArrived && DoorState == ED_Closed && FloorHeights.IsValidIndex(TargetFloor))
	{
		FVector Location = GetActorLocation();
		const float Distance = FloorHeights[TargetFloor] - Location.Z;
		const float Step = DeltaSeconds * 100.0f;
		if (FMath::Abs(Distance) <= Step)
		{
			Location.Z = FloorHeights[TargetFloor];
			CurrentFloor = TargetFloor;
			bArrived = 1;
			DoorState = ED_Opening;
			FloorDoors[TargetFloor]->Open();
		}
		else
		{
			Location.Z += Distance > 0.0f ? Step : -Step;
		}
		SetActorLocation(Location);
	}

	if (DoorState == ED_Closing)
	{
		DoorBlend += DeltaSeconds;
		if (DoorBlend >= 1.0f)
		{
			DoorBlend = 1.0f;
			DoorState = ED_Closed;
		}
	}
	else if (DoorState == ED_Opening)
	{
		DoorBlend -= DeltaSeconds;
		if (DoorBlend <= 0.0f)
		{
			DoorBlend = 0.0f;
			DoorState = ED_Open;
			UNavigationSystem::UpdateNavOctree(this);
		}
	}
	else
	{
		return;
	}
	const FVector Door1Open = Door1Start + Door1OpenDelta;
	const FVector Door2Open = Door2Start + Door2OpenDelta;
	Door1Component->SetRelativeLocation(Door1Open + (Door1Start - Door1Open) * DoorBlend);
	Door2Component->SetRelativeLocation(Door2Open + (Door2Start - Door2Open) * DoorBlend);
}

void AElevator::SetLinksEnabled(bool bEnabled)
{
	for (ANavLinkProxy* Link : NavLinks)
	{
		Link->SetSmartLinkEnabled(bEnabled);
		UNavigationSystem::UpdateNavOctree(Link);
	}
}

void AElevator::OnSetOn()
{
	SetLinksEnabled(true);
}

void AElevator::OnSetOff()
{
	SetLinksEnabled(false);
}
