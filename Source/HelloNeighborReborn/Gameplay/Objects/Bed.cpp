// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Human/Human.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ABed::ABed()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	bPlayerBed = false;
	FlatComponent->Type = EFlatType::FT_Static;

	ActionComponent->OnAction.BindUObject(this, &ABed::OnAction);
}

void ABed::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	AHuman* Human = Cast<AHuman>(User);
	if (!Human || Human->Mode != HM_Walk)
	{
		return;
	}

	if (bPlayerBed)
	{
		AHelloNeighborRebornGameMode* GameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode());
		if (GameMode)
		{
			GameMode->NextRound();
		}
	}
	else if (CanLieDown(Human))
	{
		Human->LieInBed(this);
	}
}

bool ABed::CanLieDown(const AHuman* Human) const
{
	const float Feet = Human->GetActorLocation().Z - Human->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	return GetActorLocation().Z + 20.0f > Feet;
}
