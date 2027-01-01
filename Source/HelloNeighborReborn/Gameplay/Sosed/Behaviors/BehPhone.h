#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehPhone.generated.h"

class AHandset;

UCLASS()
class HELLONEIGHBORREBORN_API UBehPhone : public UBehavior
{
	GENERATED_BODY()

public:
	UBehPhone();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AHandset* m_pHandset;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehPhone* FastInit(AHandset* pHandset);
};
