// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/DoorBell.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

ADoorBell::ADoorBell()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Static;

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));

	// The original also binds two empty functions to the power events
	ActionComponent->OnAction.BindUObject(this, &ADoorBell::OnAction);
}

void ADoorBell::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	// Silent while the neighbour hunts, and in levels without him
	const ASosed* Neighbour = ASosed::Get();
	if (Neighbour && !Neighbour->IsHunting())
	{
		PlayItemSound(this, Sound, true, true);
	}
}
