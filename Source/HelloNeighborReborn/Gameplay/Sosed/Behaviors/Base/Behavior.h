// UBehavior: size 0x70 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "HNTypes.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Behavior.generated.h"

class AActor;
class AFlatActor;
class AHuman;
class ATrap;
class UAnimNotify;
class UAnimSequenceBase;

// How a behavior ended (UBehavior::Finish), handed to the behavior it returns to (UBehavior::OnReturn)
enum EExitCode
{
	// Still running
	UNKNOWN_CODE = -1,
	// Done
	SUCCESS_CODE,
	// Could not be done (no path, nothing to take...)
	FAILED_CODE,
	// Interrupted: the Neighbor's state changed or a behavior below took over (ASosed::CutBehaviors)
	BREAK_CODE,
};

// The class of a behavior (UBehavior::GetClassType): the classes the Neighbor needs to tell apart
enum EBehaviorType
{
	BEH_UNKNOWN,
	BEH_ATTACK,
	BEH_MOVE,
	BEH_MOVELOW,
	BEH_INTERCEPT,
	// No class of this build uses it
	BEH_UNUSED,
	BEH_HOUSEWORK,
	BEH_HUNT,
	BEH_DEMO,
};

// The Neighbor's behaviors
//
// The Neighbor (ASosed) keeps a stack of behaviors, m_Behaviors: the first one is the root of his state (house work
// when idle, hunt, attack, demo), each later one was created by the one before it to do a part of its job (walk
// somewhere, open a door, look around, play an animation...) and returns to it when done. Only the last one (the top,
// ASosed::GetBehavior) ticks; a behavior may tick its parent too (m_bTickParent).
//
// A behavior's life:
//   - CreateBehavior<T>(pParent) pushes it onto the top of the stack, InsertBehavior<T>(pBefore, pParent) puts it right
//     after pBefore and interrupts (BREAK_CODE) every behavior after that.
//   - Its first tick calls OnStart, every tick calls OnTick.
//   - When it is done it calls Finish(code); the Neighbor's next tick pops it (ASosed::PopBehavior): Release hands the
//     code to the parent (OnReturn), calls OnDestroy and destroys the object.
//   - The Neighbor's state changes and level restores interrupt the whole stack (ASosed::CutBehaviors).
//
// Events reach the top behavior first, then go down to its parents until one of them handles them (returns true):
//   - OnListen: a sound the Neighbor hears (ASosed::Listen, chain NotifyNoise)
//   - OnCrash: something thrown hits the Neighbor (ASosed::Tick, chain NotifyCrash)
//   - OnLook: an object he sees moves (AFlatActor::Tick, chain NotifyObjectMoved)
//   - OnEffect: a firework he sees, an object the player left (AFirework, AHuman; chain NotifyEffect)
//   - OnAnimNotify: an animation notify of his (ASosed::OnAnimNotify, chain NotifyAnim)
//   - InTrap: a trap caught him (ATrap::SetGrabObject; the parents are asked directly)
//
// The classes (EBehaviorType where it is set):
//   Base/
//     UBehAction       uses an object's action component (a mechanic, a switch...)
//     UBehAnim         plays an animation of the Neighbor (the anim blueprint back afterwards if asked)
//     UBehMove         walks to a location along a nav path; doors, jumps and low passages on the way (BEH_MOVE)
//     UBehMoveDir      walks in a direction
//     UBehMoveForced   moves without a path at a fixed speed (OnGetSpeed)
//     UBehMoveLow      walks a low passage crouched (BEH_MOVELOW)

//     UBehWait         waits
//     UBehWaitChange   waits for a mechanic, a stand, a door or a switch to change
//   Attack/
//     UBehAttack       runs after the player and catches him (BEH_ATTACK)
//     UBehSetCamera    puts up a camera
//     UBehTrap         sets a trap
//   Hunt/
//     UBehHunt         searches the house: control points, the noises heard, the objects moved (BEH_HUNT)
//   UBehCheck          goes to a place to check it
//   UBehCheckDoor      checks a door
//   UBehDemo           plays a list of tasks (ASosed::m_DemoTasks) (BEH_DEMO)
//   UBehDoor           opens or closes a door on the way
//   UBehDrink          drinks
//   UBehElevator       rides an elevator
//   UBehHouseWork      the idle tasks around the house (BEH_HOUSEWORK)
//   UBehIntercept      cuts the player off (BEH_INTERCEPT)
//   UBehJerks          does the jerks
//   UBehJump           jumps a nav link
//   UBehLookAround     looks around
//   UBehPhone          answers the phone

//   UBehRadio          turns the radio on (carried back to its place first when moved)
//   UBehRepair         switches the TV off
//   UBehRestore        puts an object back
//   UBehRunning        the running script
//   UBehSleep          sleeps (bed, armchair)
//   UBehStun           stunned (a firework)
//   UBehTV             watches TV
//   UBehTake           takes an object (hand or belt)
//   UBehToilet         uses the toilet
//   UBehWashBody       takes a bath
//   UBehWashHands      washes his hands
//
// The Neighbor's state (ASosed::m_eState, ASosed::SetState) picks the root behavior; ASosed::Tick keeps the root of
// the right class (interrupting the stack otherwise):
//   NS_IDLE      UBehHouseWork: idle tasks; he notices the changes he sees (objects moved, switched, broken: their
//                ScanNoise) and goes to check them; their loudness adds up (m_fAlarm) and at 1 he hunts
//   NS_HUNT      UBehHunt: he searches the control points and the noises and changes he notices
//   NS_ATTACK    UBehAttack: he runs after the player; when the player is close enough he catches him
//   NS_DEMO      UBehDemo: the demo tasks of the level
//   NS_TUTORIAL  (no root: the tutorial scripts drive him)
// Back to idle (NS_IDLE) clears the change states and the location points of every object, so what he has seen
// already does not alarm him again.
//
// What he sees:
//   - The player: the scanner component (UScannerComponent) reports him (ASosed::OnSeePawn) unless the Neighbor
//     sleeps, plays the demo, or the player hides; idle, he reacts only when the player is in his house
//     (AHuman::IsNeighborHome) and not at home (AHuman::IsHome); hunting or attacking, the player at home sends him
//     back to idle. The distance makes the zone: green (beyond the yellow distance), yellow, red (within the red
//     distance). Attacking, he loses the player after the sensing interval plus a second without a report.
//   - His head turns to ASosed::m_pHeadSeeObject when he looks at something; while the head turns, the player's
//     visibility is sampled along the way (CalcHumanZone every 10 degrees).
//   - Hiding: if he saw the player within the last half second when the player hid, he knows where (zone red);
//     else the zone he had (ASosed::NotifyHide); both the hiding place and the player in a no-visible volume: none.
//   - Objects: every tick, the objects and the location points in the scanner's sight report their changes.
//
// What he hears: the sounds of the objects (UFlatStatics::PlaySound -> ASosed::Listen), not again within 100 units
// of the last one for 3 seconds; the behaviors decide (OnListen).
//
// What touches him:
//   - Objects thrown at him (moving faster than 100 towards him within his capsule) bounce back at 0.3 of their
//     speed; the behaviors decide (OnCrash; attacking: blinded for a while, his speed set by m_eIdleSpeed then
//     m_eAttackSpeed when it wears off).
//   - The player close (2D within 120, heights apart less than 1.3 x both capsule half heights) while he sees him and
//     is not blinded: caught (AHuman::Die), the state becomes NS_ATTACK.
//   - Traps (ATrap): InTrap.
//
// Doors: the doors he opens (UBehDoor -> ASosed::CloseDoor) are remembered while ASosed::m_bCloseDoors; once he has
// walked past one and is 100 units away from it, he closes its open parts.
//
// The objects he carries: one in the hand (the object's socket, FFlatHandleData::SosedSocket) and one on the belt
// (ASosed::TakeObject, ASosed::DoRelease, ASosed::GetFlat).
//
// Level restore (the game mode's OnRestoreLevel -> ASosed::Rebuild): idle at his start location, every behavior
// interrupted and released, no object carried, the control points of the level gathered again.
//
// Speeds (ASosed::SetSpeed): m_fStealUp, m_fWalk, m_fRun by ESpeedCharacter; m_eIdleSpeed, m_eHuntSpeed and
// m_eAttackSpeed pick them per state.
//
// Debug (ASosed): bDebugBehavior prints the behaviors' names (m_strName), bDebugLocation his location, bRenderScanner
// the scanner's sight, bRenderPath his path.
//
// Exit codes, by convention:
//   SUCCESS_CODE  the behavior did its job
//   FAILED_CODE   it could not (UBehMove: no path)
//   BREAK_CODE    it was interrupted before it was done
// A parent usually goes on with its next step on SUCCESS_CODE and gives up its own job on the others.
//
// States (m_nState) are the behaviors' own: each class numbers the steps of its job.
//
// Names (m_strName) default to "UnknownBehavior"; the classes set their own.
//
// The player (m_pHuman) is found when the behavior is created; GetHuman finds him again when he was not there yet.
UCLASS()
class HELLONEIGHBORREBORN_API UBehavior : public UObject
{
	GENERATED_BODY()

public:
	UBehavior();

	virtual void BeginDestroy() override;
	virtual UWorld* GetWorld() const override;

	// Never called (no class overrides it)
	virtual void Create();
	// The Neighbor ticks the top behavior: OnStart the first time, OnTick, then the parent's tick if m_bTickParent; a
	// hunting Neighbor who sees the player attacks
	virtual void Tick(float DeltaTime);
	// Popped from the Neighbor's behaviors (ASosed::PopBehavior): the parent gets the exit code, OnDestroy, then the
	// object is destroyed
	virtual void Release();
	// A child behavior ended with the code
	virtual void OnReturn(EExitCode eExitCode);
	// A trap caught the Neighbor (base: the parents decide)
	virtual bool InTrap(ATrap* pTrap);
	// What the Neighbor is doing for the HUD and the scripts (GetMode)
	virtual EBehaviorMode GetSosedMode();
	// Whether a running behavior may be interrupted (IsInterruptable; doors and jumps may not)
	virtual bool IsStoppable();
	// The first tick
	virtual void OnStart();
	// Released: undoes what the behavior changed
	virtual void OnDestroy();
	// Every tick
	virtual void OnTick(float DeltaTime);
	// The Neighbor hears a sound (true: handled)
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor);
	// Something thrown hits the Neighbor (true: handled)
	virtual bool OnCrash(AFlatActor* pActor);
	// An object the Neighbor sees moves (true: handled)
	virtual bool OnLook(AFlatActor* pActor);
	// A firework the Neighbor sees (SF_Firework), an object the player left in his sight (SF_LeftObject)
	virtual bool OnEffect(ESosedEffect eEffect, AActor* pActor);
	// An animation notify of the Neighbor (true: handled)
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation);
	// The Neighbor's scan tasks changed (true: handled); bInterrupt: a task to do at once
	virtual bool OnScanChanged(bool bInterrupt);
	// The Neighbor's capsule hit an actor (true: handled)
	virtual bool OnHit(AActor* pActor);
	// The Neighbor's speed when the behavior moves him itself (zero: his velocity, ASosed::GetSpeed)
	virtual FVector OnGetSpeed();

	// Set up by CreateBehavior/InsertBehavior: the parent, the Neighbor and the player
	void Init(UBehavior* pParent);
	// Ends the behavior: the Neighbor pops it on his next tick
	void Finish(EExitCode eExitCode);
	// The player (found again if not known)
	AHuman* GetHuman();
	// The Neighbor's walk speed (ASosed::SetSpeed)
	void SetSosedSpeed(ESpeedCharacter eSpeed);

	// Whether the behavior ended (Finish)
	bool IsReleased() const { return m_eExitCode != UNKNOWN_CODE; }
	EBehaviorType GetClassType() const { return m_eClassType; }

	// The events, from this behavior down to its parents until one handles them
	void NotifyAnim(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation);
	void NotifyCrash(AFlatActor* pActor);
	void NotifyEffect(ESosedEffect eEffect, AActor* pActor);
	void NotifyNoise(const FSound& Sound, const FVector& Location, AFlatActor* pActor);
	void NotifyObjectMoved(AFlatActor* pActor);
	void NotifyScanChanged(bool bInterrupt);
	void NotifyHit(AActor* pActor);

	ASosed* m_pSosed;   // 0x28
	AHuman* m_pHuman;   // 0x30
	// The behavior's own state machine
	int32 m_nState;   // 0x38
	// For the debug output (ASosed::bDebugBehavior)
	FString m_strName;   // 0x40
	// The behavior it returns to (null: a root)
	UBehavior* m_pParent;   // 0x50
	// 0x58 - 0x60: never set or read
	uint8 Pad_58[0x8];
	EExitCode m_eExitCode;   // 0x60
	EBehaviorType m_eClassType;   // 0x64
	// OnStart was called
	bool m_bStarted;   // 0x68
	// The parent ticks too
	bool m_bTickParent;   // 0x69
	// Ticks also under other behaviors (ASosed::Tick)
	bool m_bTickAlways;   // 0x6A


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehavior* GetChildBehavior();   // flags 0x04020401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	EBehaviorMode GetMode();   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	bool IsInterruptable();   // flags 0x04020401, parms 0x1
};

// Creates a behavior on top of the Neighbor's behaviors; pParent: the behavior it returns to (null: a root)
template<class T>
T* CreateBehavior(UBehavior* pParent)
{
	T* pNew = NewObject<T>();
	pNew->Init(pParent);
	ASosed::FindSosed()->PushBehavior(pNew);
	return pNew;
}

// Creates a behavior right after pBeforeBehavior in the Neighbor's behaviors (null: as the root), interrupting the
// behaviors after it; pParent: the behavior it returns to
//
// The behaviors after pBeforeBehavior get BREAK_CODE at once but stay on the stack until the Neighbor's next tick,
// which pops and releases them from the top down to the new one; so a behavior that inserts a child of its own
// (InsertBehavior<T>(this, this)) gives up whatever its current children were doing, and the child starts running on
// that next tick. InsertBehavior<T>(NULL, NULL) replaces the whole stack with a new root (the Neighbor starting to
// hunt). Fails (an assert) when pBeforeBehavior is not one of the Neighbor's behaviors.
template<class T>
T* InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pParent)
{
	T* pNew = NewObject<T>();
	pNew->Init(pParent);
	ASosed* pSosed = ASosed::FindSosed();
	pSosed->CutBehaviors(pBeforeBehavior);
	verify( pSosed->InsertBehavior( pBeforeBehavior, pNew ) );
	return pNew;
}
