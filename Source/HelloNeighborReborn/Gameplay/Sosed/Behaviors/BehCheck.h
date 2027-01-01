// UBehCheck: size 0x90 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheck.generated.h"

class AFlatActor;
class AWindow;

// Checks an object or a place (UBehHunt's tasks; UBehAttack: the player's hiding place): a door is checked
// (UBehCheckDoor), then a camera or a trap at it; a cupboard is checked (UBehCheckCupboard); a window from the side of
// its nearest glass (a trap in front of it, or boarded up); under a bed (the player there: caught); flour is followed to
// the last point of its trail; else a look around, then a trap that went off is set again, a camera of the player's put
// back, a TV on switched off, a switch changed toggled back
UCLASS()
class HELLONEIGHBORREBORN_API UBehCheck : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheck();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	// The object to check and the place to go (pLocation: when given; a window: its center)
	void FastCheck(AFlatActor* pTarget, const FVector* pLocation);

	AFlatActor* m_pTarget;   // 0x70
	// The target when it is a window (FastCheck)
	AWindow* m_pWindow;   // 0x78
	// Where to go (zero: the target itself)
	FVector m_vLocation;   // 0x80
	// Cleared when it starts, never read
	bool m_bFound;   // 0x8C

};