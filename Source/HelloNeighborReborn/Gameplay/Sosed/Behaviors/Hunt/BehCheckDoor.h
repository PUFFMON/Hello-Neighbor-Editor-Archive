// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheckDoor.generated.h"

class ADoor;

UCLASS()
class HELLONEIGHBORREBORN_API UBehCheckDoor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheckDoor();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ADoor* pDoor);

protected:
	virtual void OnDestroy() override;
	virtual void OnStart() override;

private:
	ADoor* m_pDoor;
};
