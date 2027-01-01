// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehLookAround.generated.h"

class AHuman;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehLookAround : public UBehavior
{
	GENERATED_BODY()

public:
	UBehLookAround();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void InitParam(bool bSeeAround);

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	void OnVisibleHuman(AHuman* pHuman);
	FDelegateHandle m_HandleDelegate;
	bool m_bSeeAround;
};
