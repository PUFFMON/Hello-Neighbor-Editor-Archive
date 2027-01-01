// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Blueprint/UserWidget.h"
#include "Inventory.generated.h"

class AFlatActor;
class AHuman;
class UImage;

struct FIgnoreMove
{
	AFlatActor* pObject;
	float timeLeft;

	FIgnoreMove(AFlatActor* Param0, float Param1)
	{
		pObject = Param0;
		timeLeft = Param1;
	}
	FIgnoreMove()
	{
		pObject = nullptr;
		timeLeft = 0.0f;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API UInventory : public UUserWidget
{
	GENERATED_BODY()

public:
	UInventory(const FObjectInitializer& ObjectInitializer);

	enum ESlots
	{
		NOT_FREE_SLOT = -1,
		SLOT1 = 0,
		SLOT2 = 1,
		SLOT3 = 2,
		SLOT4 = 3,
		MAX_SLOTS = 4,
	};

private:
	// The images belong to the widget, so this list has no UPROPERTY (the game has none either).
	TArray<UImage*> m_Slots;


public:
	virtual void PostInitProperties() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	ESlots GetFreeSlot();
	AFlatActor* GetObjectBySlot(ESlots NumSlot) const;

	UFUNCTION(BlueprintPure, Category = "Inventory", meta = (DisplayName = "GetCurrentObject"))
	AFlatActor* GetCurrentObject() const;

	ESlots GetSlotByObject(AFlatActor* pObject);
	bool AddObject(AFlatActor* pObject);

	UFUNCTION(BlueprintCallable, Category = "Inventory", meta = (DisplayName = "RemoveObject"))
	bool RemoveObject(AFlatActor* Object);

	AFlatActor* RemoveSelectObject(bool bNeedFree, ESlots* pNextSlot);
	void SelectSlot(ESlots NumSlot);
	ESlots GetSelectSlot() const { return m_eSelectSlot; }
	void Load(const FJsonObject* pJsonObject);
	void Save(FJsonObject* pJsonObject) const;

	UFUNCTION(BlueprintPure, Category = "Inventory", meta = (DisplayName = "GetActorsInSlots"))
	const TArray<AFlatActor*>& GetActorsInSlots() const { return m_ActorSlots; }


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory", meta = (DisplayName = "ShowInventory"))
	void ShowInventory(int32 SelectSlot);


public:
	AHuman* GetHuman() const { return m_pHuman; }

private:
	TArray<AFlatActor*> m_ActorSlots;
	ESlots m_eSelectSlot;
	TDoubleLinkedList<FIgnoreMove> ignoreMoves;
	AHuman* m_pHuman;

protected:
	UFUNCTION(BlueprintCallable, Category = "HelloNeighbor")
	void AddSlot(UImage* Image);

	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory", meta = (DisplayName = "HideInventory"))
	void HideInventory();
};
