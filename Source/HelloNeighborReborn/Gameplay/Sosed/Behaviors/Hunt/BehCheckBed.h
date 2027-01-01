// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheckBed.generated.h"

class ABed;

UCLASS()
class HELLONEIGHBORREBORN_API UBehCheckBed : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheckBed();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ABed* pCupboard);

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	ABed* m_pBed;
};
