#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDrink.generated.h"

class ADrink;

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

	ADrink* m_pDrink;
	float m_fTime;
	uint8 Pad_7C[0x14];
};
