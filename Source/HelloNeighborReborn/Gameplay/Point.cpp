#include "HelloNeighborReborn.h"
#include "Gameplay/Point.h"

APoint::APoint()
{
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("SpriteComponent"));
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = SpriteComponent;
}

void APoint::BeginPlay()
{
	Super::BeginPlay();
}

void APoint::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}