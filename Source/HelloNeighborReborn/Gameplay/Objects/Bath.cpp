#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Human/HideHumanComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ABath::ABath()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	HideHumanComponent = CreateDefaultSubobject<UHideHumanComponent>(TEXT("HideHumanComponent"));
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ABath::OnAction);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ABath::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (pHuman && pHuman->m_nHideState == 0 && GetHideHumanComponent()->bActual)
	{
		pHuman->Hide(this);
	}
}