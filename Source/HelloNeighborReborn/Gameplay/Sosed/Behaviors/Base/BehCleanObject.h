// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCleanObject.generated.h"

class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UBehCleanObject : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCleanObject();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	AFlatActor* CheckObject(const FHitResult& hit);
	AFlatActor* m_pObject;
};
