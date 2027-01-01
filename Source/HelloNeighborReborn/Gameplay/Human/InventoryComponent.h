// UInventoryComponent: size 0xE0 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "InventoryComponent.generated.h"

class AFlatActor;

// The player's inventory: 4 slots of objects
UCLASS()
class HELLONEIGHBORREBORN_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	virtual void InitializeComponent() override;

	// Puts an object into a free slot
	void Add(AFlatActor* item, int32 index);

	TArray<AFlatActor*> items;   // 0xD0
};