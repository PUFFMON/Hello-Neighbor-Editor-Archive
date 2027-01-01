#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWaitChange.generated.h"

class ADoor;
class AFlatActor;
class AMechanic;
class AStand;
class ASwitcher;

UCLASS()
class HELLONEIGHBORREBORN_API UBehWaitChange : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWaitChange();

	virtual void OnTick(float DeltaTime) override;

	AMechanic* pMechanic;
	AStand* pStand;
	ADoor* pDoor;
	ASwitcher* pSwitcher;
	TArray<bool> m_States;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehWaitChange* FastInit(AFlatActor* pTarget);
};
