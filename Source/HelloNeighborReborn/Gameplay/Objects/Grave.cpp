// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Grave.h"

AGrave::AGrave()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;

	Soil = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Soil"));
	Soil->AttachTo(StaticMeshComponent);

	ActionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ActionBox"));
	ActionBox->AttachTo(StaticMeshComponent);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AGrave::BeginPlay()
{
	Super::BeginPlay();

	Digs = 0;
}

void AGrave::Dig()
{
	if (Digs < 4)
	{
		++Digs;
		FVector Location = Soil->GetRelativeTransform().GetLocation();
		Location.Z -= Digs < 4 ? 15.0f : 140.0f;
		Soil->SetRelativeLocation(Location);
	}
}
