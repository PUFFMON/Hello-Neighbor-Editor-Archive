// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/NavLinks.h"
#include "AI/Navigation/NavLinkProxy.h"

AOutDoors::AOutDoors()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);

	Door1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door1Component"));
	Door1Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	Door1Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Door1Component->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);
	Door1Component->AttachTo(StaticMeshComponent);

	Door2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door2Component"));
	Door2Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Block);
	Door2Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Door2Component->SetCollisionResponseToChannel(ECC_Flat, ECR_Block);
	Door2Component->AttachTo(StaticMeshComponent);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AOutDoors::BeginPlay()
{
	Super::BeginPlay();

	Door1Start = Door1Component->GetRelativeTransform().GetLocation();
	Door2Start = Door2Component->GetRelativeTransform().GetLocation();
	Blend = 1.0f;
	State = OS_Closed;
	NavLink = nullptr;
	UpdateNavLink();
}

void AOutDoors::Open()
{
	if (State == OS_Closed || State == OS_Closing)
	{
		State = OS_Opening;
	}
}

void AOutDoors::Close()
{
	if (State == OS_Open || State == OS_Opening)
	{
		State = OS_Closing;
	}
}

void AOutDoors::MoveDoors()
{
	const FVector Door1Open = Door1Start + Door1OpenDelta;
	const FVector Door2Open = Door2Start + Door2OpenDelta;
	Door1Component->SetRelativeLocation(Door1Open + (Door1Start - Door1Open) * Blend);
	Door2Component->SetRelativeLocation(Door2Open + (Door2Start - Door2Open) * Blend);
}

void AOutDoors::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == OS_Closing)
	{
		Blend += DeltaSeconds;
		if (Blend >= 1.0f)
		{
			// The original does not remove the link here
			Blend = 1.0f;
			State = OS_Closed;
		}
		MoveDoors();
	}
	else if (State == OS_Opening)
	{
		Blend -= DeltaSeconds;
		if (Blend <= 0.0f)
		{
			Blend = 0.0f;
			State = OS_Open;
			MoveDoors();
			UpdateNavLink();
			return;
		}
		MoveDoors();
	}
}

void AOutDoors::UpdateNavLink()
{
	if (State != OS_Open)
	{
		if (NavLink)
		{
			NavLink->Destroy();
			NavLink = nullptr;
		}
		return;
	}
	if (NavLink)
	{
		return;
	}

	// Only if there is a floor in front of the doors
	const FVector Start = StaticMeshComponent->Bounds.Origin + GetActorRotation().Vector() * 100.0f;
	FHitResult Hit;
	if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody))
	{
		return;
	}

	const FBox Box = StaticMeshComponent->Bounds.GetBox() + Door1Component->Bounds.GetBox() + Door2Component->Bounds.GetBox();
	const FVector Center = Box.GetCenter();
	NavLink = NavLinks::Spawn(this, StaticMeshComponent, FVector(Center.X, Center.Y, Box.Min.Z));
	NavLink->PointLinks[0].Left = FVector(0.0f, -60.0f, 15.0f);
	NavLink->PointLinks[0].Right = FVector(0.0f, 60.0f, 15.0f);
}
