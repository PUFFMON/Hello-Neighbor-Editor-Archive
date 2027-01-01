#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Ladder.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ALadder::ALadder()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ALadder::BeginPlay()
{
	Super::BeginPlay();
}

void ALadder::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ALadder::CheckEnterBack(const FVector& Location)
{
	FVector vDirection = Location - GetCenter();
	vDirection.Z = 0.0f;
	vDirection.Normalize();
	return FMath::Acos(-GetFrontVector() | vDirection) < 20.0f * PI / 180.0f;
}

bool ALadder::CheckEnterFront(const FVector& Location)
{
	FVector vDirection = Location - GetCenter();
	vDirection.Z = 0.0f;
	vDirection.Normalize();
	return FMath::Acos(vDirection | GetFrontVector()) < 20.0f * PI / 180.0f;
}

FVector ALadder::GetFrontVector()
{
	FVector vFront = (GetActorRotation() - FRotator(0.0f, 90.0f, 0.0f)).Vector();
	vFront.Z = 0.0f;
	vFront.Normalize();
	return vFront;
}

FRotator ALadder::GetFrontView()
{
	return FRotator(0.0f, GetActorRotation().Yaw + 90.0f, 0.0f);
}
