#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bed.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Human/HideHumanComponent.h"

ABed::ABed()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &ABed::OnAction);
	HideHumanComponent = CreateDefaultSubobject<UHideHumanComponent>(TEXT("HideHumanComponent"));
	FlatComponent->Type = EFlatType::FT_Static;
	bPlayerBed = false;
}

void ABed::BeginPlay()
{
	Super::BeginPlay();
}

void ABed::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

bool ABed::CheckHuman(AHuman* pHuman)
{
	return pHuman->GetActorLocation().Z - pHuman->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() < GetActorLocation().Z + 20.0f;
}

void ABed::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	AHuman* pHuman = Cast<AHuman>(pActor);
	if (pHuman && pHuman->m_nHideState == 0)
	{
		if (bPlayerBed)
		{
			Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode())->RestoreLevel();
			return;
		}
		if (CheckHuman(pHuman) && GetHideHumanComponent()->bActual)
		{
			pHuman->Hide(this);
		}
	}
}
