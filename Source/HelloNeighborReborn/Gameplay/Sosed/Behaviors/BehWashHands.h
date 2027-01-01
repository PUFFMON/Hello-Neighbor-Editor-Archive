// UBehWashHands: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWashHands.generated.h"

class AWashStand;

// Washes his hands at a wash stand: the start animation, the loop animation for 10 seconds, the end animation (the
// stand's blueprint gets the notifies of the start and end animations)
UCLASS()
class HELLONEIGHBORREBORN_API UBehWashHands : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWashHands();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	AWashStand* m_pWashStand;   // 0x78
	// The washing time left
	float m_fTime;   // 0x80

};
