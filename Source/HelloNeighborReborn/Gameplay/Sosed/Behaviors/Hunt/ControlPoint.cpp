#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/ControlPoint.h"
#if WITH_EDITORONLY_DATA
#include "Components/ArrowComponent.h"
#endif

AControlPoint::AControlPoint()
	: m_eState(PS_POINT_NOT_VERIFIED)
{
#if WITH_EDITORONLY_DATA
	// (in editor builds only: the game's constructor has no trace of it, while the Blueprints cooked by the editor have
	// it as their root, Default__ControlPoint:ArrowComponent)
	RootComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
#endif
}

void AControlPoint::BeginPlay()
{
	Super::BeginPlay();
}