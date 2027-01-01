// UBehDoor: size 0xA0 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDoor.generated.h"

class ADoor;

// Goes through a door on the way (UBehMove): to the near end of its nav link, the open door animation, the door opening
// at its notify (the stronger the more he tried), through to the far end and the door closed behind him (not while he
// attacks). A chair under the handle on his side: pushed away (UBehPushActor); on the other side: he knocks until the
// third knock throws it off. It cannot be interrupted.
//
// States: 18 opening, 2 waiting for the door, 4 walking through, 19 closing, 25 closing it back (it opened on him),
// 31 the chair pushed, 49 to the near end, 51 knocking, 24 locked
UCLASS()
class HELLONEIGHBORREBORN_API UBehDoor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDoor();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual bool IsStoppable() override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	ADoor* m_pDoor;   // 0x70
	// The ends of the door's nav link, the near one first
	FVector m_vNear;   // 0x78
	FVector m_vFar;   // 0x84
	// The times he tried to open it
	uint32 m_nTries;   // 0x90
	// Time waiting for the door
	float m_fTime;   // 0x94
	int32 m_nKnocks;   // 0x98

private:
	// To the near end if not there, then the open door animation
	void StartOpen();
	// To the near end if not there, then the close door animation
	void StartClose();
	// Through to the far end
	void WalkThrough();
};
