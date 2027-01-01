// UBehWaitChange: size 0xA8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWaitChange.generated.h"

class ADoor;
class AFlatActor;
class AMechanic;
class AStand;
class ASwitcher;

// Waits for a mechanic, a stand or a switcher to change (a door: nothing, it never ends): a mechanic or a switcher closed (off) when it was
// open (on), or the other way; a stand ends when a part's state differs from the one of the start
UCLASS()
class HELLONEIGHBORREBORN_API UBehWaitChange : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWaitChange();

	virtual void OnTick(float DeltaTime) override;

	// The object waited for (one of them; the others null)
	AMechanic* pMechanic;   // 0x78
	AStand* pStand;   // 0x80
	ADoor* pDoor;   // 0x88
	ASwitcher* pSwitcher;   // 0x90
	// Closed or closing (off or turning off) when the wait began: one per part
	TArray<bool> m_States;   // 0x98


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehWaitChange* FastInit(AFlatActor* pTarget);   // flags 0x04020401, parms 0x10
};
