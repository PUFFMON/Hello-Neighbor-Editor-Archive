// UInventory: size 0x298 in the original build, class flags 0x20901080, config Engine

#pragma once

#include "HNTypes.h"
#include "Inventory.generated.h"

class AFlatActor;
class AHuman;
class UImage;

// An item taken out of the inventory that the player's capsule still ignores for a moment (size 0x10)
struct FInventoryIgnore
{
	AFlatActor* pActor;   // 0x0
	float fTime;   // 0x8
};

// The player's inventory widget: the slot images (the blueprint adds them with AddSlot) and the items in them; the
// selected item is held in the hand
UCLASS()
class HELLONEIGHBORREBORN_API UInventory : public UUserWidget
{
	GENERATED_BODY()

public:
	UInventory(const FObjectInitializer& ObjectInitializer);

	virtual void PostInitProperties() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Puts the item into a free slot, selected and in the hand (the item in the hand goes back into its slot); false
	// when no slot is free or the item has no icon
	bool Add(AFlatActor* pItem);
	// Selects a slot: its item in the hand
	void SelectSlot(int32 NumSlot);
	// Takes the selected item out (its slot empty), with the slot of the next item (after it, else before it; -1: none)
	AFlatActor* Retrieve(int32* pNextSlot);
	// The selected item (null: none)
	AFlatActor* GetCurrentItem();
	// The first empty slot (-1: none)
	int32 GetFreeSlot();
	// The inventory widget of the player (null: none)
	static UInventory* GetInventory(AHuman* pHuman);
	// The item in a slot (null: none or no such slot)
	AFlatActor* GetItem(int32 Index);
	// The item taken out of its slot (the slot image emptied); false: not in the inventory
	bool RestoreSlot(AFlatActor* pItem);

	// The slot images
	TArray<UImage*> m_Slots;   // 0x248
	// The items in the slots (null: empty)
	TArray<AFlatActor*> m_Items;   // 0x258
	// The selected slot (-1: none)
	int32 m_nSelected;   // 0x268
	// Items taken out that the player's capsule still ignores
	TDoubleLinkedList<FInventoryIgnore> m_IgnoreItems;   // 0x270
	AHuman* m_pHuman;   // 0x290


protected:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void AddSlot(UImage* Image);   // flags 0x04080401, parms 0x8

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void HideInventory();   // flags 0x08080800, parms 0x0

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void ShowInventory(int32 SelectSlot);   // flags 0x08080800, parms 0x4
};
