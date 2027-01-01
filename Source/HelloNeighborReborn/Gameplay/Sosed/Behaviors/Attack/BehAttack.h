// UBehAttack: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAttack.generated.h"

class AHuman;
class ATrap;

// Goes after the player (BEH_ATTACK): the afraid animation when he spots him, then cuts him off when he can reach
// him (UBehIntercept, ASosed::IsTargetReachable), else walks to him; a jump when he is above him. Lost: to where he was
// seen last, a look around; still lost: the Neighbor hunts (UBehHunt), at that place from the door nearest to it, a
// camera there and the hiding places around it first. Far enough from the player: glue thrown (ASosed::OnThrowGlue).
// Hit by something thrown: blinded (ASosed::m_nBlindState). Caught by a trap: the in trap animation, then a jump out.
UCLASS()
class HELLONEIGHBORREBORN_API UBehAttack : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAttack();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual bool InTrap(ATrap* pTrap) override;
	virtual EBehaviorMode GetSosedMode() override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnCrash(AFlatActor* pActor) override;

	// He knows where the player is even unseen (never set)
	bool m_bAlwaysSee;   // 0x70
	// ASosed::OnSeeHuman bound to OnVisibleHuman, ASosed::OnLostHuman to OnLostHuman
	FDelegateHandle m_hSeeHuman;   // 0x78
	FDelegateHandle m_hLostHuman;   // 0x80

private:
	// After the player: the cut off when he can reach him, else the walk (the running one goes on to him)
	void GoToHuman();
	void OnVisibleHuman(AHuman* pHuman);
	void OnLostHuman();
};
