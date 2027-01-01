// UBehSetBucket: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSetBucket.generated.h"

class ADoor;

// Sets a bucket on a door the player came through: walks to it, closes it (5 seconds at most), the bucket set on it
// (ADoor::TrySetBucket).
//
// States: 49 walking to it, 13 the close animation, 2 waiting for it to close, 24 done
UCLASS()
class HELLONEIGHBORREBORN_API UBehSetBucket : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSetBucket();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	ADoor* m_pDoor;   // 0x70
	float m_fTime;   // 0x78
};
