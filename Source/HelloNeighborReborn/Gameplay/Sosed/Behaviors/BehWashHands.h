#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWashHands.generated.h"

class AWashStand;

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

	AWashStand* m_pWashStand;
	float m_fTime;
};
