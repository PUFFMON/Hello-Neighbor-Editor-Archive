#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/ChildPapep.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AChildPapep::AChildPapep()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void AChildPapep::BeginPlay()
{
	AFlatActor::BeginPlay();
}

void AChildPapep::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (!bAircraft)
	{
		return;
	}
	FVector vLinear = GetPrimitiveComponent()->GetPhysicsLinearVelocity();
	if (vLinear.Size2D() > 100.0f && GetPrimitiveComponent()->GetPhysicsAngularVelocity().Size() < 10.0f)
	{
		float fSpeed = FMath::Min(FMath::Abs(vLinear.Z), 17.0f);
		vLinear.Z = copysignf(1.0f, vLinear.Z) * fSpeed;
	}
	else
	{
		for (int32 i = 0; i < 3; i++)
		{
			float fSpeed = FMath::Min(FMath::Abs(vLinear[i]), 200.0f);
			vLinear[i] = copysignf(1.0f, vLinear[i]) * fSpeed;
		}
		FVector vAngular = GetPrimitiveComponent()->GetPhysicsAngularVelocity();
		for (int32 i = 0; i < 3; i++)
		{
			float fSpeed = FMath::Min(FMath::Abs(vAngular[i]), 90.0f);
			vAngular[i] = copysignf(1.0f, vAngular[i]) * fSpeed;
		}
		GetPrimitiveComponent()->SetPhysicsAngularVelocity(vAngular);
	}
	GetPrimitiveComponent()->SetPhysicsLinearVelocity(vLinear);
}
