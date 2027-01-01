// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWashHands.generated.h"

class AWashStand;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS()
class HELLONEIGHBORREBORN_API UBehWashHands : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWashHands();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(AWashStand* pWashStand, float* pTime);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;

private:
	AWashStand* m_pWashStand;
	float m_fTime;
};
