// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Blueprint/UserWidget.h"
#include "Inventory.generated.h"

class AFlatActor;
class UImage;

UCLASS()
class HELLONEIGHBORREBORN_API UInventory : public UUserWidget
{
	GENERATED_BODY()

public:
	/** The widget that is on screen. Set by AddSlot. */
	static UInventory* Instance;

	// The four slots and what is in them
	TArray<UImage*> Slots;
	TArray<AFlatActor*> Items;

	/** Selected slot, -1 at the start. */
	int32 Selected;

	UInventory(const FObjectInitializer& ObjectInitializer);

	/** First slot without a picture, or -1. */
	int32 FindFreeSlot() const;

	/** Puts the item into the first free slot and selects that slot. */
	void AddItem(AFlatActor* Item);

	/** Empties the slot of this item. */
	bool RemoveItem(AFlatActor* Item);

	/** Empties the selected slot. NextSlot: the next slot that has an item, or -1. */
	bool RemoveSelected(int32& NextSlot);


	friend class AHuman;

protected:
	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void AddSlot(UImage* Image);

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void HideInventory();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void ShowInventory(int32 SelectSlot);
};
