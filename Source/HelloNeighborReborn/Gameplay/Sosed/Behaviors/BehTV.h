// UBehTV: size 0xF8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTV.generated.h"

class AChair;
class ABed;
class ATV;
class ATumbler;

// Watches TV: to the TV (carried back to its place first when moved, then restored), switched on (no electricity: to the
// tumbler that cuts it, switched on), a bed or a chair facing it within 600 to sit on, else a chair in front of it that
// he moves to face it and sits on (none: failed); he watches (the sit animation and every other time a random one) until
// 8 animations played and the time is up, stands up, goes back to the TV and switches it off
UCLASS()
class HELLONEIGHBORREBORN_API UBehTV : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTV();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	// A bed, else a chair, within 600 of the TV that faces it and stands in front of it, else a chair in front of it to
	// move: walked to (state 21)
	bool SearchSeat();

	ATV* m_pTV;   // 0x70
	// The seat found
	ABed* m_pBed;   // 0x78
	AChair* m_pChair;   // 0x80
	// The tumbler cutting the TV's electricity
	ATumbler* m_pTumbler;   // 0x88
	// The animations played sitting
	int32 m_nCount;   // 0x90
	// The time left to watch
	float m_fTime;   // 0x94
	// The rotation of the chair (turned away by more than 5 when he gets there: failed)
	FRotator m_rChair;   // 0x98
	// He goes to the chair to move it
	bool m_bMoveChair;   // 0xA4
	// 0xA8 - 0xF8: never used by the code of the game; the constructor clears the members below only
	uint8 Pad_A8[0x28];
	void* m_pUnusedD0;   // 0xD0
	uint8 Pad_D8[0x8];
	TArray<void*> m_UnusedE0;   // 0xE0
	int32 m_nUnusedF0;   // 0xF0
	bool m_bUnusedF4;   // 0xF4
};
