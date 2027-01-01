// UBehRunning: size 0xA8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRunning.generated.h"

class AFlashlight;
class ALock;
class ALockpick;
class FGuiTexture;

// The chase (ASosed::RunningData; started by UBehHouseWork when the player enters the activate volume): the start
// matinee, then the Neighbor (a flashlight in his hand) teleported after the player, attacking, at each stage the
// player leaves too early or stays too long in:
//   1-2 the keys' volumes (the volume's keys time; two wrong keys of its group tried: the other keys fit the lock)
//   3-4 the garages' volumes (the garage time; their mechanic doors leave the navigation alone)
//   6-7 the bed's volume (the bed time, or the player hiding in the bed): he goes to the bed (9), the final animation
//       under it (10), the garages' switchers off, he goes to the end point (11); nothing goes on from there
// Attacking, he runs when the player is less than 200 away and walks when farther (never: the behavior's mode is not
// BM_Attack). The player dead: his items dropped, the level restored, the player back at his start point.
UCLASS()
class HELLONEIGHBORREBORN_API UBehRunning : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRunning();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	// UBehAttack after the player (always seeing him), at walking speed
	void Attack();
	// The Neighbor teleported onto the ground under the point (200 down at most), else at the point
	void TeleportTo(AActor* pPoint);
	// AHuman::OnUseLockpick: a wrong key of the current keys group (not tried before) kept; from the second one on,
	// the keys of the group not tried get the lock's first code
	void OnApplyLockpick(ALockpick* pLockpick, ALock* pLock, bool bSuccess);

	// 0 the start matinee, 1-13 the stages; hides UBehavior::m_nState
	int32 m_nState;   // 0x70
	// The time left in the current volume
	float m_fTime;   // 0x74
	// In his hand during the chase
	AFlashlight* m_pFlashlight;   // 0x78
	// The wrong keys tried of the current keys group
	TArray<ALockpick*> m_TriedKeys;   // 0x80
	// The keys data or the garage data of the current volume
	int32 m_nIndex;   // 0x90
	// The player hid in the bed (the music stopped, the fear back)
	bool m_bHidden;   // 0x94
	// The final image on the gameplay HUD's root (never set in this build)
	FGuiTexture* m_pFinal;   // 0x98
	// AHuman::OnUseLockpick bound to OnApplyLockpick
	FDelegateHandle m_hUseLockpick;   // 0xA0

private:
	UFUNCTION()
	void OnMatineeEnd();   // flags 0x00040401, parms 0x0
};
