#include "HelloNeighborReborn.h"
#include "UMG/Inventory.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"

UInventory::UInventory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	m_nSelected = -1;
	m_pHuman = NULL;
}

static FSlateBrush EmptySlotBrush()
{
	FSlateBrush Brush;
	Brush.ImageSize = FVector2D::ZeroVector;
	return Brush;
}

void UInventory::PostInitProperties()
{
	Super::PostInitProperties();
}

void UInventory::NativeConstruct()
{
	m_pHuman = Cast<AHuman>(GetOwningPlayerPawn());
	Super::NativeConstruct();
}

void UInventory::NativeDestruct()
{
	m_IgnoreItems.Empty();
	m_pHuman = nullptr;
	Super::NativeDestruct();
}

void UInventory::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	TickIgnore(InDeltaTime);
}

void UInventory::TickIgnore(float InDeltaTime)
{
	if (!m_pHuman)
	{
		return;
	}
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

void UInventory::AddSlot(UImage* Image)
{
	m_Slots.Add(Image);
	m_Items.Add(NULL);
}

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
	if (!IsValid(pHuman)) return nullptr;
	{
	}
	for (TGameObjectIterator<UInventory> It; It; ++It)
	{
		if (It->GetWorld() == pHuman->GetWorld() && It->m_pHuman == pHuman)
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
