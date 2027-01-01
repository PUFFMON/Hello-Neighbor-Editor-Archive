// AHuman: size 0xC50 in the original build, class flags 0x20900080, config Game

#pragma once

#include "HNTypes.h"
#include "Human.generated.h"

class ACupboard;
class ADoor;
class AFlatActor;
class AFlour;
class AGameplayHUD;
class ALadder;
class ALock;
class ALockpick;
class APostProcessVolume;
class ASosed;
class ATrap;
class AWindow;
class UAudioComponent;
class UBoxComponent;
class UCameraComponent;
class UInventoryComponent;
class ULeftHandleComponent;
class UMaterialInstanceDynamic;
class USoundCue;
class USpringArmComponent;

// The action input pressed or released: a listener that takes it sets the flag (bound by the scenarios)
DECLARE_MULTICAST_DELEGATE_OneParam(FHumanAction, bool&);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FHumanUseLockpick, ALockpick*, ALock*, bool);

// The player slipping: Time seconds along Direction (the view when it began), size 0x20
struct FHumanSlip
{
	float Time;   // 0x0
	float Elapsed;   // 0x4
	FVector Direction;   // 0x8
	AActor* pCause;   // 0x18

	FHumanSlip(float InTime, const FVector& InDirection, AActor* InCause)
		: Time(InTime), Elapsed(0.0f), Direction(InDirection), pCause(InCause)
	{
	}
};

// The player. Hide states (m_nHideState): 0 free, 1 caught by a trap, 2 in a cupboard, 3 at a hiding place (under a
// table), 4 caught by the Neighbor, 5 slipping, 6 frightened (a spider), 7 on a ladder, 8 looking through a keyhole,
// 9 climbing through a window. The hands (m_eHandsState) take an object in front (holding the action input), keep it
// in the inventory, hold the selected item, throw it (holding the drop input) or put it down.
UCLASS()
class HELLONEIGHBORREBORN_API AHuman : public ACharacter
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHumanEvent, EHumanEvent, type);   // flags 0x00130000, parms 0x1

public:
	AHuman();
	~AHuman();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

	// Hides the player at a place (a table: its UHideHumanComponent)
	void Hide(AFlatActor* pPlace);
	// Hides the player in a cupboard (it opens; the player stands in it)
	void CupboardHide(ACupboard* pCupboard);
	// Back from hiding: hide state 0, the movement active again (also how the rifle lets the player go)
	void Unhide();
	// Puts the object held away (its rotation to the yaw alone; the inventory then keeps it)
	void StoreObject(AFlatActor* pObject);
	// Where the player's camera is and where it looks (the control rotation)
	FVector GetCameraLocation();
	FRotator GetCameraRotation();
	// Whether the player sees a location: nothing between it and the camera (but the player and pIgnore), and on the
	// screen
	bool IsPlayerSee(const FVector& Location, AActor* pIgnore);
	// Slips (longer if already slipping)
	void SetSlipping(float Time, AActor* pCause);
	// Caught by the Neighbor and it has played out
	bool IsDead();
	// The hide state (m_nHideState)
	int32 GetState();
	UBoxComponent* GetHome() const { return Home; }
	// The cupboard the player hides in (hide state 2), the place he hides at (hide state 3)
	ACupboard* GetCupboard();
	AFlatActor* GetHidePlace();
	// The fear effect (m_bFear)
	void SetFear(bool bFear);
	// Caught by the Neighbor: the view turns to Location (his head)
	void Die(const FVector& Location);
	// The walk speed: 1 walking, 2 running (a third of it in glue)
	void SetSpeed(uint8 nSpeed);
	// Stops looking through a keyhole: bInstant, the camera goes straight back (the door opened), else the way it came
	void Unpeek(bool bInstant);
	// Caught by a trap (ATrap::SetGrabObject)
	void MakeTrapped(ATrap* pTrap);
	// Back at the player start, as at the level start (BeginPlay, each level restore, the scenarios)
	void Reborn();
	// Keeps the view within Angle of where it looks now on an axis of the control rotation's Euler angles (0 roll,
	// 1 pitch, 2 yaw), or frees it
	void SetFixRotation(bool bFix, int32 Axis, float Angle);
	// The selected inventory item (null: none)
	AFlatActor* GetCurrentItem();
	// The controller as a player controller
	APlayerController* GetPlayerController();
	// Whether a location (an actor's) is in the upright cylinder of the player's capsule: its radius around, its half
	// height above and below
	bool IsCylinderInside(const FVector& vLocation);
	bool IsCylinderInside(AActor* pActor);

	// The player (found by FindHuman, set in BeginPlay)
	static AHuman* m_pThis;
	// How much of the player (6 points of the capsule, 0.16 each) an eye at Location sees: looking along Direction
	// within AngleH x AngleV degrees and Distance, or all around (bAround); nothing while hiding or in a no-visible volume
	float CalcVisibility(const FVector& Location, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore, bool bAround);
	float CalcVisibility(const FVector& Location, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore);
	float CalcVisibility(const FVector& Location, float Distance, const TArray<AActor*>& Ignore);
	// Whether an eye sees a point: within Distance, nothing in between (but Ignore), and within the angles of Direction
	static bool CalcVisible(UWorld* pWorld, const FVector& Point, const FVector& Eye, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore);
	static bool CalcVisible(UWorld* pWorld, const FVector& Point, const FVector& Eye, float Distance, const TArray<AActor*>* pIgnore);

private:
	// The input (SetupPlayerInputComponent); the Off handlers are the released ones
	void InputTurnX(float Value);
	void InputTurnY(float Value);
	void InputMoveFront(float Value);
	void InputMoveRight(float Value);
	void InputFrontOff();
	void InputActionOn();
	void InputActionOff();
	void InputDropOn();
	void InputDropOff();
	void InputApplyOn();
	void InputApplyOff();
	void InputJump();
	void InputRunOn();
	void InputRunOff();
	void InputCrouch();
	void InputSlot1();
	void InputSlot2();
	void InputSlot3();
	void InputSlot4();
	// Takes the item of an inventory slot into the hands (the one in them goes back); the selected slot: puts it away
	void SelectSlot(int32 Slot);
	// The first object the view reaches within PassiveDistance (an AFlatActor, not held unless bHeld; water and the
	// landscape stop it), the player, his hiding place and the item in the hands ignored
	bool CastObject(FHitResult& OutHit, bool bHeld);
	// Starts looking through the keyhole of a door
	void PeekDoor(ADoor* pDoor);
	// Climbs through the nearest broken glass part of a window that the view reaches
	void WindowClimb(AWindow* pWindow);
	// The rotation between A and B (by Euler angles, the short way round)
	static FRotator LerpRotation(const FRotator& A, const FRotator& B, float Alpha);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PassiveDistance;   // 0x7A0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActiveDistance;   // 0x7A4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* DieSound;   // 0x7A8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ULeftHandleComponent* LeftHandleComponent;   // 0x7B0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInventoryComponent* InventoryComponent;   // 0x7B8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent1;   // 0x7C0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent2;   // 0x7C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent3;   // 0x7D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound RunStepSound;   // 0x7D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FFearParams m_FearParams;   // 0x7E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CrouchStepSound;   // 0x840

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound WalkStepSound;   // 0x850

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SosedNearSound1;   // 0x860

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SosedNearSound2;   // 0x868

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SosedNearSound3;   // 0x870

	UPROPERTY(BlueprintAssignable)
	FHumanEvent OnHumanEvent;   // 0x878

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpringArmComponent* SpringArm;   // 0x888

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;   // 0x890

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* BodyPointForScanner;   // 0x898

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* LegsPointForScanner;   // 0x8A0

protected:
	// The player's house (set by the blueprint): the Neighbor does not mind him in there
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Home;   // 0x8A8

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fWalkSpeed;   // 0x8B0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fRunSpeed;   // 0x8B4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fPowerThrow;   // 0x8B8

	// The action input pressed (its hold time starts) and released
	FHumanAction OnActionPressed;   // 0x8C0
	FHumanAction OnActionReleased;   // 0x930
	// A lockpick used on a lock (whether it opened)
	FHumanUseLockpick OnUseLockpick;   // 0x9A0
	// How long the drop input has been held with the item in the hands (HS_SWEEP; over 0.2 it is thrown)
	float m_fThrowTime;   // 0xA10
	AGameplayHUD* m_pHUD;   // 0xA18
	// Caught by a trap (hide state 1): the trap, when the jump input was pressed (the last 16; 4 within 4 seconds free
	// the player), the camera roll shake (1 while it plays: its phase and amplitude), the control rotation then
	ATrap* m_pTrap;   // 0xA20
	TArray<float> m_JumpTimes;   // 0xA28
	int32 m_nShake;   // 0xA38
	float m_fShakePhase;   // 0xA3C
	float m_fShakeAmplitude;   // 0xA40
	FRotator m_rTrapRotation;   // 0xA44
	// In a cupboard (hide state 2): 0 walking in front of it, 1 turning to face out of it, 2 standing in it, 3 walking
	// out; where in front of it, the movement input while in it
	int32 m_nCupboardState;   // 0xA50
	ACupboard* m_pCupboard;   // 0xA58
	FVector m_vCupboardLocation;   // 0xA60
	FVector m_vCupboardMove;   // 0xA6C
	// At a hiding place (hide state 3): 0 to the front of it, 1 under it, 2 hidden, 3 back to the front, 4 back to the
	// start; the place, the start, the front and under points, the move alpha, the time there, the pitch still to turn
	int32 m_nHideStep;   // 0xA78
	AFlatActor* m_pHidePlace;   // 0xA80
	FVector m_vHideStart;   // 0xA88
	FVector m_vHideFront;   // 0xA94
	FVector m_vHideUnder;   // 0xAA0
	float m_fHideAlpha;   // 0xAAC
	float m_fHideTime;   // 0xAB0
	float m_fHidePitch;   // 0xAB4
	// Caught by the Neighbor (m_nHideState 4): 1 while it plays out, 2 once over (the level restores); the view turns
	// to his head first (its yaw from and to, the turn's alpha)
	int32 m_nCaughtState;   // 0xAB8
	float m_fCaughtTime;   // 0xABC
	float m_fCaughtYawFrom;   // 0xAC0
	float m_fCaughtYawTo;   // 0xAC4
	float m_fCaughtAlpha;   // 0xAC8
	// A screen effect (a bucket of water falling from a door on the player): its kind, applied, duration, color, alpha
	int32 m_nEffect;   // 0xACC
	bool m_bEffectStarted;   // 0xAD0
	float m_fEffectTime;   // 0xAD4
	FVector m_vEffectColor;   // 0xAD8
	float m_fEffectAlpha;   // 0xAE4
	// The steps: the location at the last tick, the distance walked since the last step sound
	FVector m_vStepLocation;   // 0xAE8
	float m_fStepDistance;   // 0xAF4
	// On a ladder (hide state 7): 0 climbing, 1 getting on at the top, 2 getting off at the top; the climb input (up
	// over 0), where it began (the top), the control rotation then, the get-on alpha, got on at the top
	int32 m_nLadderState;   // 0xAF8
	ALadder* m_pLadder;   // 0xB00
	float m_fLadderInput;   // 0xB08
	FVector m_vLadderLocation;   // 0xB0C
	FRotator m_rLadderRotation;   // 0xB18
	float m_fLadderAlpha;   // 0xB24
	bool m_bLadderTop;   // 0xB28
	// Looking through a keyhole (hide state 8): 0 the camera goes to the keyhole, 1 into it, 2 looking, 3 out of it,
	// 4 and 5 back; the side of the door, the camera place and the control rotation before, the camera place at the
	// keyhole and its world location, the door
	int32 m_nPeekState;   // 0xB30
	bool m_bPeekFront;   // 0xB34
	FVector m_vPeekCameraLocation;   // 0xB38
	FRotator m_rPeekRotation;   // 0xB44
	FVector m_vPeekCamera;   // 0xB50
	FVector m_vPeekCameraWorld;   // 0xB5C
	ADoor* m_pPeekDoor;   // 0xB68
	// Climbing through a window (hide state 9): 0 to it, 1 up, 2 through, 3 down, 4 landing; the direction through it
	// (towards the player), its center, the capsule radius, the start of each step, the floor height beyond it, the
	// control rotation at each step, the distance from the start (always 0), the step alpha, the window
	int32 m_nWindowState;   // 0xB70
	FVector m_vWindowDirection;   // 0xB74
	FVector m_vWindowCenter;   // 0xB80
	float m_fWindowRadius;   // 0xB8C
	FVector m_vWindowStart;   // 0xB90
	float m_fWindowFloor;   // 0xB9C
	FRotator m_rWindowRotation;   // 0xBA0
	float m_fWindowDistance;   // 0xBAC
	float m_fWindowAlpha;   // 0xBB0
	AWindow* m_pWindow;   // 0xBB8
	// The player hides (under a table: AHuman::Hide); 0: not hiding
	int32 m_nHideState;   // 0xBC0
	// The run input is held, running (the eye height bobs: the phase, the eye height when it began)
	bool m_bRun;   // 0xBC4
	bool m_bRunning;   // 0xBC5
	float m_fRunPhase;   // 0xBC8
	float m_fRunEyeHeight;   // 0xBCC
	// The eye height at BeginPlay (Unhide restores it)
	float m_fBaseEyeHeight;   // 0xBD0
	// The forward input is ignored until released (off a ladder at the bottom after getting on at the top)
	bool m_bFrontBlocked;   // 0xBD4
	ASosed* m_pSosed;   // 0xBD8
	// Slipping (a banana), null when not
	FHumanSlip* m_pSlip;   // 0xBE0
	EHandsState m_eHandsState;   // 0xBE8
	// The object being taken (HS_START_DRAG to HS_CATCH), the slot to select after a throw or a change
	AFlatActor* m_pMemDragObject;   // 0xBF0
	int32 m_nMemSlot;   // 0xBF8
	// The speed set (SetSpeed)
	uint8 m_nSpeed;   // 0xBFC
	// How long the action input has been held (-1: released, or taken)
	float m_fActionTime;   // 0xC00
	// The flour the player walks in (AFlour)
	AFlour* m_pFlour;   // 0xC08
	// In glue (AGlue): a third of the speed, no jump
	uint8 m_bGlue : 1;   // 0xC10 mask 0x1
	// Time left in the hide state (6: frightened by a spider)
	float m_fHideStateTime;   // 0xC14
	// The view kept on an axis (SetFixRotation): the angles allowed, the Euler angles kept, which axes
	FVector m_vFixAngle;   // 0xC18
	FVector m_vFixRotation;   // 0xC24
	bool m_bFixAxis[3];   // 0xC30

private:
	UPROPERTY(Transient)
	UMaterialInstanceDynamic* PostProcessFearDynamic;   // 0xC38

public:

private:
	UPROPERTY(Transient)
	APostProcessVolume* EyePostProcessVolume;   // 0xC40

public:


public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void ChangeHandsState(EHandsState OldState, EHandsState NewState);   // flags 0x08020800, parms 0x2

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventSlippingOnBanana();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static AHuman* FindHuman();   // flags 0x04022401, parms 0x8

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	AFlatActor* GetDragObject() const;   // flags 0x54020401, parms 0x8

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EHandsState> GetHandsState() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void InTrap();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsPutFootPrintsFlour() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OutTrap();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void RefreshGameData();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetHandsState(EHandsState NewState);   // flags 0x04020401, parms 0x1
};
