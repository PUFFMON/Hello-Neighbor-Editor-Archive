// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Table.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/HideHumanComponent.h"

ATable::ATable()
{
	HideHumanComponent = CreateDefaultSubobject<UHideHumanComponent>(TEXT("HideHumanComponent"));
}

void ATable::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	if (SpecialComponent != StaticMeshComponent)
	{
		Super::OnAction(pActionMaker, SpecialComponent);
	}
}
