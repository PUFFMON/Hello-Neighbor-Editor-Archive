// UBehPushActor: size 0x78 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehPushActor.generated.h"

// Pushes an object out of the way: stops, turns to it, the push animation; at its notify the object flies off (a chair
// under a door's handle: off the door) and the objects flying do not count as changes for a while.
//
// State: 24 pushing
UCLASS()
class HELLONEIGHBORREBORN_API UBehPushActor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehPushActor();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	AFlatActor* m_pObject;   // 0x70
};
