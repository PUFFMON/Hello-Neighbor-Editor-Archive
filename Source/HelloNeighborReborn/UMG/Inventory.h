#pragma once

#include "HNTypes.h"
#include "Inventory.generated.h"

class AFlatActor;
class AHuman;
class UImage;

struct FInventoryIgnore
{
	AFlatActor* pActor;
	float fTime;
};

UCLASS()
class HELLONEIGHBORREBORN_API UInventory : public UUserWidget
{
	GENERATED_BODY()

public:
	UInventory(const FObjectInitializer& ObjectInitializer);

	virtual void PostInitProperties() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	bool Add(AFlatActor* pItem);
	void SelectSlot(int32 NumSlot);
	AFlatActor* Retrieve(int32* pNextSlot);
	AFlatActor* GetCurrentItem();
	int32 GetFreeSlot();
	static UInventory* GetInventory(AHuman* pHuman);
	AFlatActor* GetItem(int32 Index);
	bool RestoreSlot(AFlatActor* pItem);

	void TickIgnore(float DeltaTime);

	TArray<UImage*> m_Slots;
	TArray<AFlatActor*> m_Items;
	int32 m_nSelected;
	TDoubleLinkedList<FInventoryIgnore> m_IgnoreItems;
	AHuman* m_pHuman;

protected:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void AddSlot(UImage* Image);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void HideInventory();

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void ShowInventory(int32 SelectSlot);
};
