// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Wall.h"
#include "Framework/Util.h"

AWall::AWall()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->Mode = EFlatMode::FM_Hold;
	m_bPickUp = false;
	state = ES_NONE;
}

void AWall::BeginPlay()
{
	Super::BeginPlay();
	state = ES_NONE;
}

void AWall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (state == ES_EJECTING)
	{
		const float localSpeed = FMath::Min(DeltaTime * 1000.0f, 50.0f - ejectDistance);
		SetActorLocation(GetActorLocation() + ejectDir * localSpeed);
		ejectDistance += localSpeed;
		if (ejectDistance >= 50.0f)
		{
			state = ES_FREE;
			FlatComponent->SetMode(EFlatMode::FM_Free);
			GetPrimitiveComponent()->SetPhysicsLinearVelocity(FVector::ZeroVector);
		}
	}
	else if (state == ES_FREE)
	{
		timeLeft -= DeltaTime;
		if (timeLeft <= 0.0f)
		{
			FlatComponent->SetMode(EFlatMode::FM_Delete);
			state = ES_NONE;
		}
	}
}

void AWall::Eject(const FVector& direction)
{
	if (FlatComponent->Mode == EFlatMode::FM_Hold)
	{
		state = ES_EJECTING;
		ejectDir = direction;
		ejectDistance = 0.0f;
		timeLeft = 1.0f;
	}
}
