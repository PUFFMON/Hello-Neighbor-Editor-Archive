// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "UMG/Inventory.h"
#include "Framework/Util.h"
#include "Components/CapsuleComponent.h"
#include "Components/Image.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

static TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode* FindIgnore(const TDoubleLinkedList<FIgnoreMove>& List, const AFlatActor* pObject)
{
	for (TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode* pNode = List.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		if (pNode->GetValue().pObject == pObject)
		{
			return pNode;
		}
	}
	return nullptr;
}

/** What the player's look trace and the neighbor do with an object. */
static void SetObjectResponse(AFlatActor* pObject, ECollisionResponse Response)
{
	UPrimitiveComponent* pComponent = pObject->GetPrimitiveComponent();
	if (pComponent)
	{
		pComponent->SetCollisionResponseToChannel(ECC_Visibility, Response);
		pComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, Response);
	}
}

UInventory::UInventory(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	m_eSelectSlot = NOT_FREE_SLOT;
	m_pHuman = nullptr;
}

void UInventory::PostInitProperties()
{
	Super::PostInitProperties();
	m_pHuman = AHuman::FindHuman();
}

void UInventory::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	TArray<TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode*> Removed;
	for (TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode* pNode = ignoreMoves.GetHead(); pNode; pNode = pNode->GetNextNode())
	{
		pNode->GetValue().timeLeft -= InDeltaTime;
		if (pNode->GetValue().timeLeft <= 0.0f)
		{
			Removed.Add(pNode);
			m_pHuman->GetCapsuleComponent()->MoveIgnoreActors.Remove(pNode->GetValue().pObject);
		}
	}
	for (int32 i = 0; i < Removed.Num(); ++i)
	{
		ignoreMoves.RemoveNode(Removed[i]);
	}
}

void UInventory::AddSlot(UImage* Image)
{
	m_Slots.Add(Image);
	m_ActorSlots.Add(nullptr);
}

UInventory::ESlots UInventory::GetFreeSlot()
{
	for (int32 i = 0; i < m_Slots.Num(); ++i)
	{
		if (!m_Slots[i]->Brush.HasUObject())
		{
			return (ESlots)i;
		}
	}
	return NOT_FREE_SLOT;
}

AFlatActor* UInventory::GetObjectBySlot(ESlots NumSlot) const
{
	return NumSlot >= 0 && NumSlot < m_ActorSlots.Num() ? m_ActorSlots[NumSlot] : nullptr;
}

AFlatActor* UInventory::GetCurrentObject() const
{
	return GetObjectBySlot(m_eSelectSlot);
}

UInventory::ESlots UInventory::GetSlotByObject(AFlatActor* pObject)
{
	for (int32 i = 0; i < m_ActorSlots.Num(); ++i)
	{
		if (m_ActorSlots[i] == pObject)
		{
			return (ESlots)i;
		}
	}
	return NOT_FREE_SLOT;
}

bool UInventory::AddObject(AFlatActor* pObject)
{
	if (!pObject)
	{
		return false;
	}
	const ESlots eSlot = GetFreeSlot();
	if (eSlot == NOT_FREE_SLOT)
	{
		return false;
	}
	if (!pObject->FlatComponent || !pObject->FlatComponent->ItemIcon)
	{
		return false;
	}
	AFlatActor* pCurrent = GetCurrentObject();
	if (pCurrent)
	{
		pCurrent->FlatComponent->SetMode(EFlatMode::FM_Inventory);
		pCurrent->DetachRootComponentFromParent(true);
	}
	m_eSelectSlot = eSlot;
	m_ActorSlots[eSlot] = pObject;
	m_Slots[eSlot]->SetBrushFromTexture(pObject->FlatComponent->ItemIcon, true);
	ShowInventory(eSlot);
	if (TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode* pNode = FindIgnore(ignoreMoves, pObject))
	{
		ignoreMoves.RemoveNode(pNode);
	}
	pObject->FlatComponent->SetMode(EFlatMode::FM_HumanHand);
	m_pHuman->GetCapsuleComponent()->MoveIgnoreActors.AddUnique(pObject);
	pObject->OnTakeLeftHandle();
	pObject->GetRootComponent()->AttachToComponent(m_pHuman->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, pObject->FlatComponent->Handle.HumanSocket);
	SetObjectResponse(pObject, ECR_Ignore);
	return true;
}

bool UInventory::RemoveObject(AFlatActor* Object)
{
	if (!Object)
	{
		return false;
	}
	const ESlots eSlot = GetSlotByObject(Object);
	if (eSlot == NOT_FREE_SLOT)
	{
		return false;
	}
	Object->FlatComponent->SetMode(EFlatMode::FM_Free);
	SetObjectResponse(Object, ECR_Block);
	FSlateBrush Brush;
	Brush.ImageSize = FVector2D::ZeroVector;
	m_Slots[eSlot]->SetBrush(Brush);
	m_ActorSlots[eSlot] = nullptr;
	return true;
}

AFlatActor* UInventory::RemoveSelectObject(bool bNeedFree, ESlots* pNextSlot)
{
	AFlatActor* pObject = GetCurrentObject();
	if (!pObject)
	{
		return nullptr;
	}
	pObject->DetachRootComponentFromParent(true);
	if (bNeedFree)
	{
		pObject->FlatComponent->SetMode(EFlatMode::FM_Free);
	}
	SetObjectResponse(pObject, ECR_Block);
	FSlateBrush Brush;
	Brush.ImageSize = FVector2D::ZeroVector;
	m_Slots[m_eSelectSlot]->SetBrush(Brush);
	m_ActorSlots[m_eSelectSlot] = nullptr;
	// the thrown object must leave the player before it collides with them again
	if (TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode* pNode = FindIgnore(ignoreMoves, pObject))
	{
		pNode->GetValue().timeLeft = 0.05f;
	}
	else
	{
		ignoreMoves.AddTail(FIgnoreMove(pObject, 0.05f));
	}
	ESlots eNextSlot = NOT_FREE_SLOT;
	for (int32 i = m_eSelectSlot + 1; i < MAX_SLOTS; ++i)
	{
		if (m_ActorSlots[i])
		{
			eNextSlot = (ESlots)i;
			break;
		}
	}
	if (eNextSlot == NOT_FREE_SLOT)
	{
		for (int32 i = 0; i < m_eSelectSlot; ++i)
		{
			if (m_ActorSlots[i])
			{
				eNextSlot = (ESlots)i;
				break;
			}
		}
	}
	if (pNextSlot)
	{
		*pNextSlot = eNextSlot;
	}
	return pObject;
}

void UInventory::SelectSlot(ESlots NumSlot)
{
	if (m_eSelectSlot != NumSlot)
	{
		AFlatActor* pCurrent = GetCurrentObject();
		if (pCurrent)
		{
			pCurrent->FlatComponent->SetMode(EFlatMode::FM_Inventory);
			pCurrent->DetachRootComponentFromParent(true);
		}
		m_eSelectSlot = NumSlot;
		AFlatActor* pObject = GetCurrentObject();
		if (pObject)
		{
			pObject->FlatComponent->SetMode(EFlatMode::FM_HumanHand);
			pObject->OnTakeLeftHandle();
			pObject->GetRootComponent()->AttachToComponent(m_pHuman->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, pObject->FlatComponent->Handle.HumanSocket);
		}
	}
	ShowInventory(NumSlot);
}

void UInventory::Load(const FJsonObject* pJsonObject)
{
	for (int32 i = 0; i < MAX_SLOTS; ++i)
	{
		FString srName;
		if (pJsonObject->TryGetStringField(TEXT("Slot_") + FString::FromInt(i), srName) && !GetObjectBySlot((ESlots)i))
		{
			AFlatActor* pObject = FindActorByName<AFlatActor>(srName);
			if (pObject && pObject->FlatComponent->ItemIcon)
			{
				m_ActorSlots[i] = pObject;
				m_Slots[i]->SetBrushFromTexture(pObject->FlatComponent->ItemIcon, true);
				if (TDoubleLinkedList<FIgnoreMove>::TDoubleLinkedListNode* pNode = FindIgnore(ignoreMoves, pObject))
				{
					ignoreMoves.RemoveNode(pNode);
				}
				pObject->FlatComponent->SetMode(EFlatMode::FM_Inventory);
				m_pHuman->GetCapsuleComponent()->MoveIgnoreActors.AddUnique(pObject);
				SetObjectResponse(pObject, ECR_Ignore);
			}
		}
	}
}

void UInventory::Save(FJsonObject* pJsonObject) const
{
	for (int32 i = 0; i < MAX_SLOTS; ++i)
	{
		const FString srSlot = TEXT("Slot_") + FString::FromInt(i);
		AFlatActor* pObject = GetObjectBySlot((ESlots)i);
		if (pObject)
		{
			pJsonObject->SetStringField(srSlot, pObject->GetName());
		}
	}
	pJsonObject->SetNumberField(TEXT("SelectSlot"), (double)m_eSelectSlot);
}
