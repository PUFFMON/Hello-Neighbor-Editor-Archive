// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAnim.generated.h"

class UAnimationAsset;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehAnim : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAnim();

	void FastInit(UAnimationAsset* pAnimation, int32 nCount, bool bDiscardState);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual void OnDestroy() override;

private:
	UAnimationAsset* m_pAnimation;

	bool discardState;
	int32 count;
	float m_fTimerHover;
};
