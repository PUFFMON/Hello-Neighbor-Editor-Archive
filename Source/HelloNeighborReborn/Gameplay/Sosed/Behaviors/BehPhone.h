// UBehPhone: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehPhone.generated.h"

class AHandset;

// Answers the phone: to the handset, picks it up for a second, puts it back on the phone
UCLASS()
class HELLONEIGHBORREBORN_API UBehPhone : public UBehavior
{
	GENERATED_BODY()

public:
	UBehPhone();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AHandset* m_pHandset;   // 0x78


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehPhone* FastInit(AHandset* pHandset);   // flags 0x04020401, parms 0x10
};
