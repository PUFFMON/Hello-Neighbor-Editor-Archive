// UBehDrink: size 0x90 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDrink.generated.h"

class ADrink;

// Drinks: takes the drink, drinks for 7 seconds (the drink sound), puts it back; a hypnotic drink then puts him to
// sleep (UBehSleep, though with no bed or armchair given it fails at once)
UCLASS()
class HELLONEIGHBORREBORN_API UBehDrink : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDrink();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	ADrink* m_pDrink;   // 0x70
	// The drinking time left
	float m_fTime;   // 0x78
	// 0x7C - 0x90: never set or read
	uint8 Pad_7C[0x14];

};
