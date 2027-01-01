// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Framework/Util.h"

AChildPapep::AChildPapep()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	bAircraft = false;
}

void AChildPapep::BeginPlay()
{
	Super::BeginPlay();
}

static void LimitVector(FVector& Vector, float Limit)
{
	for (int32 i = 0; i < 3; ++i)
	{
		Vector[i] = FMath::Clamp(Vector[i], -Limit, Limit);
	}
}

void AChildPapep::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!bAircraft)
	{
		return;
	}
	FVector velocity = GetPrimitiveComponent()->GetPhysicsLinearVelocity();
	if (velocity.Size2D() > 100.0f && GetPrimitiveComponent()->GetPhysicsAngularVelocity().Size() < 10.0f)
	{
		velocity.Z = FMath::Clamp(velocity.Z, -17.0f, 17.0f);
	}
	else
	{
		LimitVector(velocity, 200.0f);
		FVector angular = GetPrimitiveComponent()->GetPhysicsAngularVelocity();
		LimitVector(angular, 90.0f);
		GetPrimitiveComponent()->SetPhysicsAngularVelocity(angular);
	}
	GetPrimitiveComponent()->SetPhysicsLinearVelocity(velocity);
}
