// UBehRadio: size 0x98 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRadio.generated.h"

class ARadio;

// Goes to the radio: moved away from its place, he carries it back (and stays there); off, he plays the on/off
// animation (and stays there too: the animation's return is not handled)
UCLASS()
class HELLONEIGHBORREBORN_API UBehRadio : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRadio();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	// 0x78 - 0x80: never set or read
	uint8 Pad_78[0x8];
	ARadio* m_pRadio;   // 0x80
	// 0x88 - 0x98: never set or read
	uint8 Pad_88[0x10];

};
