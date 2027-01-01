// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Wall.h"

AWall::AWall()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->Mode = EFlatMode::FM_Hold;
}

bool AWall::CanTake() const
{
	return false;
}

void AWall::BeginPlay()
{
	Super::BeginPlay();

	State = WS_Whole;
}

void AWall::Push(const FVector& NewDirection)
{
	if (FlatComponent->Mode == EFlatMode::FM_Hold)
	{
		Direction = NewDirection;
		State = WS_Pushed;
		Distance = 0.0f;
		Time = 1.0f;
	}
}

void AWall::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == WS_Pushed)
	{
		const float Step = FMath::Min(DeltaSeconds * 1000.0f, 50.0f - Distance);
		SetActorLocation(GetActorLocation() + Direction * Step);
		Distance += Step;
		if (Distance >= 50.0f)
		{
			State = WS_Loose;
			FlatComponent->SetMode(EFlatMode::FM_Free);
			GetRootPrimitive()->GetBodyInstance()->SetLinearVelocity(FVector::ZeroVector, false);
		}
	}
	else if (State == WS_Loose)
	{
		Time -= DeltaSeconds;
		if (Time <= 0.0f)
		{
			FlatComponent->SetMode(EFlatMode::FM_Delete);
			State = WS_Whole;
		}
	}
}
