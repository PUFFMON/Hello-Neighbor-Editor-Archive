// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	/** Four slots of an older inventory; the player uses the UInventory widget. */
	TArray<AFlatActor*> Items;

	virtual void InitializeComponent() override;
};
