#include "HelloNeighborReborn.h"
#include "Gameplay/Label.h"
#include "Components/WidgetComponent.h"
#include "Gameplay/Human/Human.h"

ALabel::ALabel()
{
	PrimaryActorTick.bCanEverTick = true;
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("SpriteComponent"));
	RootComponent = SpriteComponent;
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void ALabel::BeginPlay()
{
	Super::BeginPlay();
	m_pHuman = AHuman::FindHuman();
}

void ALabel::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ALabel::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!m_pHuman)
	{
		return;
	}
	if (!bHidden)
	{
		if (!WidgetComponent->IsVisible())
		{
			WidgetComponent->SetVisibility(true);
		}
	}
	else if (WidgetComponent->IsVisible())
	{
		WidgetComponent->SetVisibility(false);
	}
}
