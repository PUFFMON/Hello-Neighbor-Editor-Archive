// UBehAction: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAction.generated.h"

class AFlatActor;
class AMechanic;

// Uses an object's action component: the open door animation, then the action; a mechanic (or a switcher) is waited
// for until it changes (UBehWaitChange)
UCLASS()
class HELLONEIGHBORREBORN_API UBehAction : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAction();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	// The object used
	AFlatActor* m_pTarget;   // 0x78
	// The mechanic the action moves (null: the object itself, waited for when it is a switcher)
	AMechanic* m_pMechanic;   // 0x80


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehAction* FastInit(AFlatActor* pTarget, AMechanic* pMechanic);   // flags 0x04020401, parms 0x18
};
