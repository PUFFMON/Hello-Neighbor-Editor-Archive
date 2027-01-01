// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Grave.h"
#include "Gameplay/Objects/Mechanic.h"

AGrave::AGrave()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	Soil = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Soil"));
	Soil->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ActionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ActionBox"));
	ActionBox->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Movable;
	LinkMechanic = nullptr;
	soilNum = 0;
}

void AGrave::BeginPlay()
{
	Super::BeginPlay();
	soilNum = 0;
}

void AGrave::SoilDown()
{
	if (soilNum >= 4)
	{
		return;
	}
	++soilNum;
	FVector location = Soil->GetRelativeTransform().GetLocation();
	location.Z -= (soilNum >= 4) ? 140.0f : 15.0f;
	Soil->SetRelativeLocation(location);
}

void AGrave::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
