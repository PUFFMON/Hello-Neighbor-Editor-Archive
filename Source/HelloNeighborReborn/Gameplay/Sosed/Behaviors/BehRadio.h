#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRadio.generated.h"

class ARadio;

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

	uint8 Pad_78[0x8];
	ARadio* m_pRadio;
	uint8 Pad_88[0x10];
};
