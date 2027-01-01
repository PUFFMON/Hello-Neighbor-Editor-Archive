// UBehCleanObject: size 0x78 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCleanObject.generated.h"


// Clears the way: looks for a movable object at his feet in front of him (straight, 30 degrees to each side) and pushes
// it away (UBehPushActor); none: it fails.
//
// State: 31 pushing
UCLASS()
class HELLONEIGHBORREBORN_API UBehCleanObject : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCleanObject();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	AFlatActor* m_pObject;   // 0x70

private:
	// What a hit gives to push: a movable object, not a door
	AFlatActor* GetPushable(const struct FHitResult& Hit);
};
