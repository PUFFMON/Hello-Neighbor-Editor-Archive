// UBehSleep: size 0x98 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSleep.generated.h"

class AArmChair;
class ABed;
class UBehAnim;

// Sleeps for 30 seconds in a bed or an armchair (the sleep sound, ASosed::SetSleep); a sound wakes him when he can
// hear it (awake, or a dangerous sound): seeing the player he gets up, else he hunts at once
UCLASS()
class HELLONEIGHBORREBORN_API UBehSleep : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSleep();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor) override;

	// Where he sleeps (the bed first)
	ABed* m_pBed;   // 0x78
	AArmChair* m_pArmChair;   // 0x80
	// The sleeping time left
	float m_fTime;   // 0x88
	// The looping sleep animation (ended when the time is up)
	UBehAnim* m_pSleepAnim;   // 0x90

};
