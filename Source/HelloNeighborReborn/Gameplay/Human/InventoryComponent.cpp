#include "HelloNeighborReborn.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

UInventoryComponent::UInventoryComponent()
{
	bWantsInitializeComponent = true;
	PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::InitializeComponent()
{
	Super::InitializeComponent();
	items.SetNum(4);
}

void UInventoryComponent::Add(AFlatActor* item, int32 index)
{
	check(index >= 0 && !items[index]);
	items[index] = item;
	item->FlatComponent->SetMode(EFlatMode::FM_Inventory);
}