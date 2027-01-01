// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehFall.generated.h"

class UAnimationAsset;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehFall : public UBehavior
{
	GENERATED_BODY()

public:
	UBehFall();

	void Initialize(UAnimationAsset* pAnimation);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual void Finish(EBehaviorExitCode eExitCode) override;
	virtual void OnDestroy() override;

private:
	UAnimationAsset* m_pAnimation;
};
