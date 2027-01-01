#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAction.generated.h"

class AFlatActor;
class AMechanic;

UCLASS()
class HELLONEIGHBORREBORN_API UBehAction : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAction();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AFlatActor* m_pTarget;
	AMechanic* m_pMechanic;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehAction* FastInit(AFlatActor* pTarget, AMechanic* pMechanic);
};
