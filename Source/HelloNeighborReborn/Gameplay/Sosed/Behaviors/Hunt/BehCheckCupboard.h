// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheckCupboard.generated.h"

class ACupboard;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS()
class HELLONEIGHBORREBORN_API UBehCheckCupboard : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheckCupboard();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ACupboard* pCupboard);

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;

private:
	ACupboard* m_pCupboard;
};
