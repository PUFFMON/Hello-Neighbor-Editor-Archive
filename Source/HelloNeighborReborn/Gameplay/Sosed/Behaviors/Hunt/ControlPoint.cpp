#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Hunt/ControlPoint.h"
#if WITH_EDITORONLY_DATA
#include "Components/ArrowComponent.h"
#endif

AControlPoint::AControlPoint()
	: m_eState(PS_POINT_NOT_VERIFIED)
{
#if WITH_EDITORONLY_DATA
	RootComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
#endif
}

void AControlPoint::BeginPlay()
{
	Super::BeginPlay();
}