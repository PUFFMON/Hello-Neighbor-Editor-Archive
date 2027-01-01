#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Grave.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AGrave::AGrave()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	Soil = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Soil"));
	Soil->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ActionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ActionBox"));
	ActionBox->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AGrave::BeginPlay()
{
	Super::BeginPlay();
	m_nDigs = 0;
}

void AGrave::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AGrave::SoilDown()
{
	if (m_nDigs < 4)
	{
		m_nDigs++;
		FVector Location = Soil->GetRelativeTransform().GetLocation();
		Location.Z -= m_nDigs < 4 ? 15.0f : 140.0f;
		Soil->SetRelativeLocation(Location);
	}
}