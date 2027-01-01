// ULeftHandleComponent: size 0x128 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "LeftHandleComponent.generated.h"

class AFlatActor;
class AHuman;

// An object the player's capsule still ignores for a moment after the left hand let it go (size 0x10)
struct FLeftHandleIgnore
{
	AFlatActor* pActor;   // 0x0
	float fTime;   // 0x8
};

// The player's left hand: a taken object (HangTo) flies to the hand (2000 a second), rises into it (800 a second),
// bounces and is held in front of the view (PassiveDistance away, KeepHeight under the eyes) following the look;
// dropped it goes down into an inventory slot or is put in front of the player (against what is aimed at within
// ActiveDistance)
UCLASS()
class HELLONEIGHBORREBORN_API ULeftHandleComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULeftHandleComponent();

	virtual void InitializeComponent() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Takes the object (bInstant: straight into the hand); not called in the native code
	void HangTo(AFlatActor* pActor, bool bInstant);
	// Lets the object go: down into the inventory slot (bInventory) or in front of the player
	void Drop(bool bInventory, int32 Slot);
	// The object in the hand
	AFlatActor* GetTarget();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float KeepHeight;   // 0xD0

	AHuman* pHuman;   // 0xD8
	AFlatActor* m_pTarget;   // 0xE0
	// 0: empty, 1: flying to the hand, 2: rising into it, 3: bouncing, 4: held, 5: going down, 6: going into the
	// inventory
	int32 m_nState;   // 0xE8
	// How far under its place in the hand
	float m_fDown;   // 0xEC
	// A sway of the hand (stays 0)
	float m_fSway;   // 0xF0
	float m_fBouncePhase;   // 0xF4
	float m_fBounceHeight;   // 0xF8
	// Raised by (going into the inventory: lowered by)
	float m_fHeight;   // 0xFC
	// The inventory slot it goes into
	int32 m_nSlot;   // 0x100
	// Dropped objects the player's capsule still ignores
	TDoubleLinkedList<FLeftHandleIgnore> m_IgnoreActors;   // 0x108

};
