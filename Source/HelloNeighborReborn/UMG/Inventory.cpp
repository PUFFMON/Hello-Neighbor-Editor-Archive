// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "UMG/Inventory.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"

UInventory* UInventory::Instance = nullptr;

static const int32 NumSlots = 4;

static FSlateBrush EmptyBrush()
{
	FSlateBrush Brush;
	Brush.ImageSize = FVector2D::ZeroVector;
	return Brush;
}

UInventory::UInventory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Selected = -1;
}

void UInventory::AddSlot(UImage* Image)
{
	Slots.Add(Image);
	Items.Add(nullptr);
	Instance = this;
}

int32 UInventory::FindFreeSlot() const
{
	for (int32 Index = 0; Index < Slots.Num(); ++Index)
	{
		if (!Slots[Index]->Brush.HasUObject())
		{
			return Index;
		}
	}
	return INDEX_NONE;
}

void UInventory::AddItem(AFlatActor* Item)
{
	if (!Item)
	{
		return;
	}

	const int32 Slot = FindFreeSlot();
	if (Slot != INDEX_NONE && Item->FlatComponent && Item->FlatComponent->ItemIcon)
	{
		Selected = Slot;
		Items[Slot] = Item;
		Slots[Slot]->SetBrushFromTexture(Item->FlatComponent->ItemIcon, true);
		ShowInventory(Slot);
	}
}

bool UInventory::RemoveItem(AFlatActor* Item)
{
	const int32 Slot = Item ? Items.Find(Item) : INDEX_NONE;
	if (Slot == INDEX_NONE)
	{
		return false;
	}

	Slots[Slot]->SetBrush(EmptyBrush());
	Items[Slot] = nullptr;
	return true;
}

bool UInventory::RemoveSelected(int32& NextSlot)
{
	NextSlot = INDEX_NONE;
	if (!Items.IsValidIndex(Selected) || !Items[Selected])
	{
		return false;
	}

	Slots[Selected]->SetBrush(EmptyBrush());
	Items[Selected] = nullptr;

	// To the right of the empty slot first, then from the left
	for (int32 Step = 1; Step < NumSlots; ++Step)
	{
		const int32 Slot = Selected + Step < NumSlots ? Selected + Step : Selected + Step - NumSlots;
		if (Items.IsValidIndex(Slot) && Items[Slot])
		{
			NextSlot = Slot;
			break;
		}
	}
	return true;
}
