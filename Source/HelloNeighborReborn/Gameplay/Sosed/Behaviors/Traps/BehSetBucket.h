// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSetBucket.generated.h"

class ADoor;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS()
class HELLONEIGHBORREBORN_API UBehSetBucket : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSetBucket();

	void Initialize(ADoor* const pDoor);
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;

private:
	ADoor* m_pDoor;
	float m_fTimerWait;
};
