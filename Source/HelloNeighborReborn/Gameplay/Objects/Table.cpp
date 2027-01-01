#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Table.h"
#include "Gameplay/Human/HideHumanComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ATable::ATable()
{
	ActionComponent->OnAction.BindUObject(this, &ATable::OnAction);
	HideHumanComponent = CreateDefaultSubobject<UHideHumanComponent>(TEXT("HideHumanComponent"));
}

void ATable::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	if (pComponent == StaticMeshComponent)
	{
		AHuman* pHuman = Cast<AHuman>(pActor);
		if (pHuman && pHuman->m_nHideState == 0 && HideHumanComponent->CheckHuman(pHuman) && GetHideHumanComponent()->bActual)
		{
			pHuman->Hide(this);
		}
	}
	else
	{
		Super::OnAction(pActor, pComponent);
	}
}
