// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAnimPoint.generated.h"

class ANeighborAnimPoint;

UCLASS()
class HELLONEIGHBORREBORN_API UBehAnimPoint : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAnimPoint();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ANeighborAnimPoint* pNeighborAnimPoint);

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	ANeighborAnimPoint* m_pNeighborAnimPoint;
	int32 m_nCurAnimation;
};
