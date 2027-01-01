// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRepair.generated.h"

class ATV;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS()
class HELLONEIGHBORREBORN_API UBehRepair : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRepair();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ATV* pTV);

protected:
	virtual void OnStart() override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;
	virtual void OnDestroy() override;

private:
	ATV* m_pTV;
};
