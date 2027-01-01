#include "HelloNeighborReborn.h"
#include "UMG/Inventory.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"

// The inventory: 4 slots the blueprint adds (AddSlot), each with an image (the item's icon while it holds one) and
// an item; the selected slot's item is in the player's hand (attached to the mesh at the item's HumanSocket) and
// the others are kept hidden in the FM_Inventory mode. An item taken out is ignored by the player's capsule for 0.05
// seconds more (m_IgnoreItems, checked every tick), so that it does not push the player when it is put down

UInventory::UInventory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	m_nSelected = -1;
	m_pHuman = NULL;
}

// An emptied slot's brush: no image and no size (the slot image takes no room; a brush of the default size would draw
// the slot as a white square)
static FSlateBrush EmptySlotBrush()
{
	FSlateBrush Brush;
	Brush.ImageSize = FVector2D::ZeroVector;
	return Brush;
}

// The player owning the inventory
void UInventory::PostInitProperties()
{
	Super::PostInitProperties();
	m_pHuman = AHuman::FindHuman();
}

// The items taken out stop being ignored by the player's capsule when their time is over (the list ages
// every tick)
void UInventory::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// the items taken out stop being ignored by the capsule after their time
	TArray<TDoubleLinkedList<FInventoryIgnore>::TDoubleLinkedListNode*> Removed;
	for (TDoubleLinkedList<FInventoryIgnore>::TDoubleLinkedListNode* pNode = m_IgnoreItems.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		pNode->GetValue().fTime -= InDeltaTime;
		if (pNode->GetValue().fTime <= 0.0f)
		{
			Removed.Add(pNode);
			m_pHuman->GetCapsuleComponent()->MoveIgnoreActors.Remove(pNode->GetValue().pActor);
		}
	}
	for (int32 i = 0; i < Removed.Num(); i++)
	{
		m_IgnoreItems.RemoveNode(Removed[i]);
	}
}

// A slot of the inventory: its image (from the blueprint), empty
void UInventory::AddSlot(UImage* Image)
{
	m_Slots.Add(Image);
	m_Items.Add(NULL);
}

// The first slot without an icon (-1: all are full); every slot must have its image
// (the blueprint adds them all before the inventory is used)
int32 UInventory::GetFreeSlot()
{
	int32 nSlots = m_Slots.Num();
	for (int32 i = 0; i < nSlots; i++)
	{
		UImage* pImage = m_Slots[i];
		check(pImage);
		if (!pImage->Brush.HasUObject())
		{
			return i;
		}
	}
	return -1;
}

AFlatActor* UInventory::GetCurrentItem()
{
	if (!m_Items.IsValidIndex(m_nSelected))
	{
		return NULL;
	}
	return m_Items[m_nSelected];
}

void UInventory::SelectSlot(int32 NumSlot)
{
	if (m_nSelected != NumSlot)
	{
		AFlatActor* pCurrent = GetCurrentItem();
		if (pCurrent)
		{
			pCurrent->FlatComponent->SetMode(EFlatMode::FM_Inventory);
			pCurrent->DetachRootComponentFromParent(true);
		}
		m_nSelected = NumSlot;
		pCurrent = GetCurrentItem();
		if (pCurrent)
		{
			pCurrent->GetFlatComponent()->SetMode(EFlatMode::FM_HumanHand);
			pCurrent->OnTakeLeftHandle();
			pCurrent->GetRootComponent()->AttachToComponent(m_pHuman->GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, pCurrent->GetFlatComponent()->Handle.HumanSocket);
		}
	}
	ShowInventory(NumSlot);
}

// Into the first free slot, selected: the item must have an icon (its flat component's ItemIcon); the item that
// was in the hand goes back into its slot first. Held, the item is no longer ignored for a moment but for as long
// as it is held
bool UInventory::Add(AFlatActor* pItem)
{
	if (!pItem)
	{
		return false;
	}
	int32 NumSlot = GetFreeSlot();
	if (NumSlot == -1)
	{
		return false;
	}
	if (!pItem->GetFlatComponent())
	{
		return false;
	}
	UTexture2D* pIcon = pItem->GetFlatComponent()->ItemIcon;
	if (!pIcon)
	{
		return false;
	}
	check(!m_Slots[ NumSlot ]->Brush.HasUObject());
	// the item in the hand goes back into its slot
	AFlatActor* pCurrent = GetCurrentItem();
	if (pCurrent)
	{
		m_pHuman->StoreObject(pCurrent);
		pCurrent->FlatComponent->SetMode(EFlatMode::FM_Inventory);
		pCurrent->DetachRootComponentFromParent(true);
	}
	m_nSelected = NumSlot;
	m_Items[NumSlot] = pItem;
	m_Slots[NumSlot]->SetBrushFromTexture(pIcon, true);
	ShowInventory(NumSlot);
	// held, the capsule ignores it (not just for a moment)
	for (TDoubleLinkedList<FInventoryIgnore>::TDoubleLinkedListNode* pNode = m_IgnoreItems.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		if (pNode->GetValue().pActor == pItem)
		{
			m_IgnoreItems.RemoveNode(pNode);
			break;
		}
	}
	pItem->GetFlatComponent()->SetMode(EFlatMode::FM_HumanHand);
	m_pHuman->GetCapsuleComponent()->MoveIgnoreActors.AddUnique(pItem);
	pItem->OnTakeLeftHandle();
	pItem->GetRootComponent()->AttachToComponent(m_pHuman->GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, pItem->GetFlatComponent()->Handle.HumanSocket);
	return true;
}

AFlatActor* UInventory::Retrieve(int32* pNextSlot)
{
	if (!m_Items.IsValidIndex(m_nSelected))
	{
		return NULL;
	}
	AFlatActor* pItem = m_Items[m_nSelected];
	if (!pItem)
	{
		return NULL;
	}
	pItem->DetachRootComponentFromParent(true);
	m_Slots[m_nSelected]->SetBrush(EmptySlotBrush());
	m_Items[m_nSelected] = NULL;
	// the capsule ignores it for a moment more
	bool bIgnored = false;
	for (TDoubleLinkedList<FInventoryIgnore>::TDoubleLinkedListNode* pNode = m_IgnoreItems.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		if (pNode->GetValue().pActor == pItem)
		{
			pNode->GetValue().fTime = 0.05f;
			bIgnored = true;
			break;
		}
	}
	if (!bIgnored)
	{
		FInventoryIgnore Ignore;
		Ignore.pActor = pItem;
		Ignore.fTime = 0.05f;
		m_IgnoreItems.AddTail(Ignore);
	}
	// the next item: after the selected slot, else before it
	int32 nNext = -1;
	for (int32 i = m_nSelected + 1; i < 4; i++)
	{
		if (m_Items[i])
		{
			nNext = i;
			break;
		}
	}
	if (nNext == -1)
	{
		for (int32 i = 0; i < m_nSelected; i++)
		{
			if (m_Items[i])
			{
				nNext = i;
				break;
			}
		}
	}
	if (pNextSlot)
	{
		*pNextSlot = nNext;
	}
	return pItem;
}

UInventory* UInventory::GetInventory(AHuman* pHuman)
{
	for (TGameObjectIterator<UInventory> It; It; ++It)
	{
		if (It->m_pHuman == pHuman)
		{
			return *It;
		}
	}
	return NULL;
}

AFlatActor* UInventory::GetItem(int32 Index)
{
	if (Index < 0 || Index >= m_Items.Num())
	{
		return NULL;
	}
	return m_Items[Index];
}

bool UInventory::RestoreSlot(AFlatActor* pItem)
{
	if (!pItem)
	{
		return false;
	}
	UPrimitiveComponent* pPrimitive = pItem->GetPrimitiveComponent();
	if (pPrimitive)
	{
		pPrimitive->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
		pPrimitive->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	}
	for (int32 i = 0; i < m_Items.Num(); i++)
	{
		if (m_Items[i] == pItem)
		{
			m_Slots[i]->SetBrush(EmptySlotBrush());
			m_Items[i] = NULL;
			return true;
		}
	}
	return false;
}
