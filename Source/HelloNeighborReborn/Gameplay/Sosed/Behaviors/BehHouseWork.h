// UBehHouseWork: size 0xB8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehHouseWork.generated.h"

class AHuman;

// The idle tasks around the house (BEH_HOUSEWORK, the root while idle): the Neighbor's scan tasks first (ASosed::
// m_ScanTasks), then a random house task other than the last one (SelectTask: the TV, a drink, the toilet, a bath, the
// gymnastics, washing the hands, sleep), the objects to put back (TryRestore: the ones heard, the ones moved from the
// level's auto restore list), the phone.
//   - The player seen: green: his place checked, then hunting; yellow: a look at him for the head's concentrate time,
//     then the same, or attacking when he is still yellow or red; red: attacking.
//   - A sound (awake, or a dangerous one): hunting at once when he does not see the player, else done and hunting; the
//     same object heard twice is ignored; the phone ringing: answered.
//   - An object he sees moved: hunting (an object of the auto restore list that is not back in its place is also put
//     back later).
//   - A firework: stunned (its stun time), then the next object to put back.
//   - The player caught: the hurl out matinee (ASosed::ProtoData), the level restored when it ends.
//   - The player in the running data's volume: UBehRunning.
UCLASS()
class HELLONEIGHBORREBORN_API UBehHouseWork : public UBehavior
{
	GENERATED_BODY()

public:
	UBehHouseWork();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual EBehaviorMode GetSosedMode() override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor) override;
	virtual bool OnCrash(AFlatActor* pActor) override;
	virtual bool OnLook(AFlatActor* pActor) override;
	virtual bool OnEffect(ESosedEffect eEffect, AActor* pActor) override;
	virtual bool OnScanChanged(bool bInterrupt) override;

	// The reaction to the player in sight as OnVisibleHuman (never called); true: not in sight
	bool CheckDanger();
	// A random house task other than the last one (100 tries): its type + 1 (0: none)
	int32 SelectTask();
	// The next object to put back (the last one heard, else the last one moved; the phone answered), at his stealthy
	// speed; none: the house tasks again
	void TryRestore();

	// 0 the house tasks, 1 a look at the player, 2 his place checked, 3 an object put back (or the phone answered),
	// 4 a trap set (never), 5 stunned, 6 the hurl out matinee, 7 a scan task; hides UBehavior::m_nState
	int32 m_nState;   // 0x70
	// The last house task (its type + 1)
	int32 m_nTask;   // 0x74
	// The object being put back
	AFlatActor* m_pObject;   // 0x78
	// The objects heard and the objects of the auto restore list that moved, to put back
	TArray<AFlatActor*> m_HeardObjects;   // 0x80
	TArray<AFlatActor*> m_MovedObjects;   // 0x90
	// The trap to set (none: the traps are never set)
	int32 m_nTrap;   // 0xA0
	// ASosed::OnSeeHuman bound to OnVisibleHuman
	FDelegateHandle m_hSeeHuman;   // 0xA8
	// The scan task being done
	FScanTask* m_pCurrentTask;   // 0xB0

private:
	void OnVisibleHuman(AHuman* pHuman);

	UFUNCTION()
	void OnMatineeEnd();   // flags 0x00040401, parms 0x0
};
