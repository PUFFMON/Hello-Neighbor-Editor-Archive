// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Point.h"

APoint::APoint()
{
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("SpriteComponent"));
	RootComponent = SpriteComponent;
	PrimaryActorTick.bCanEverTick = false;
}

void APoint::BeginPlay()
{
	Super::BeginPlay();
}

void APoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
