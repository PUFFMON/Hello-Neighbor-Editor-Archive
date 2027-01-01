// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Scenarios/Label.h"
#include "Gameplay/Human/Human.h"

ALabel::ALabel()
{
	PrimaryActorTick.bCanEverTick = true;
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("SpriteComponent"));
	RootComponent = SpriteComponent;
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	pHuman = nullptr;
}

void ALabel::BeginPlay()
{
	Super::BeginPlay();
	pHuman = AHuman::FindHuman();
}

void ALabel::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ALabel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (pHuman && WidgetComponent->IsVisible() == bHidden)
	{
		WidgetComponent->SetVisibility(!bHidden);
	}
}
