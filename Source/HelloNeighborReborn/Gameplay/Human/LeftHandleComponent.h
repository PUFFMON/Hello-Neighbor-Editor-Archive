// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "Containers/List.h"
#include "LeftHandleComponent.generated.h"

class AFlatActor;
class AHuman;

enum ELeftHandleState
{
	LHS_Idle,
	LHS_Fly,
	LHS_Rise,
	LHS_Wobble,
	LHS_Hold,
	LHS_Lower,
	LHS_ToInventory,
};

struct FReleasedItem
{
	AFlatActor* Item;
	float Time;
};

UCLASS()
class HELLONEIGHBORREBORN_API ULeftHandleComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULeftHandleComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "LeftHandleComponent")
	float KeepHeight;

	AHuman* Human;

	/** The item in the hand. */
	AFlatActor* Item;

	ELeftHandleState State;

	/** How far below its normal place the item still is. */
	float RiseOffset;

	float SwayPhase;
	float WobblePhase;
	float WobbleAmplitude;
	float HeightOffset;
	int32 InventorySlot;

	/** Items that were just let go; the player does not collide with them for a moment. */
	TDoubleLinkedList<FReleasedItem> Released;

	virtual void InitializeComponent() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** bInstant: the item is in the hand at once instead of flying there. */
	void Take(AFlatActor* NewItem, bool bInstant);

	/** Puts the item down in front of the player, or into UInventoryComponent. */
	void Release(bool bToInventory = false, int32 Slot = -1);
};
