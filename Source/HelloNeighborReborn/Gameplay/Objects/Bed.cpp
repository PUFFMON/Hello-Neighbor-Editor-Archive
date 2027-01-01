// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bed.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

ABed::ABed()
{
	m_fSpeedCharacterMove = 3.0f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	CharacterPoint = CreateDefaultSubobject<USceneComponent>(TEXT("CharacterPoint"));
	CharacterPoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ABed::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	AHuman* pHuman = Cast<AHuman>(pActionMaker);
	if (pHuman && pHuman->GetState() == ES_NORMAL)
	{
		pHuman->UnderBed(this);
	}
}
