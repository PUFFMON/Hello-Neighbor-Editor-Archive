// ASosed: size 0xD20 in the original build, class flags 0x20900080, config Game

#pragma once

#include "HNTypes.h"
#include "Sosed.generated.h"

class AActor;
class AControlPoint;
class ADoor;
class AElectric;
class AFlatActor;
class AHuman;
class APawn;
class ATrap;
class AVideoCamera;
class UAnimNotify;
class UAnimSequenceBase;
class UAudioComponent;
class UBehavior;
class UBoxComponent;
class UScannerComponent;

// The Neighbor saw the player (ASosed::OnSeePawn)
DECLARE_MULTICAST_DELEGATE_OneParam(FOnSeeHuman, AHuman*);

// The last sound the Neighbor heard (ASosed::Listen), size 0x28
struct FHeardSound
{
	AActor* pActor;   // 0x0
	FVector Location;   // 0x8
	// Seconds it is remembered
	float Time;   // 0x14
	FSound Sound;   // 0x18

	FHeardSound(AActor* InActor, const FVector& InLocation, const FSound& InSound, float InTime);
	FHeardSound();
};

// A door the Neighbor opened, to close behind him (ASosed::CloseDoor), size 0x18
struct FSosedDoor
{
	ADoor* pDoor;   // 0x0
	// He walked past it (moving away from it)
	bool bPassed;   // 0x8
	// His distance (2D) to the door at the last tick
	float fDistance;   // 0xC
	// 0x10 - 0x18: never set or read
	uint8 Pad_10[0x8];
};

// The Neighbor
UCLASS()
class HELLONEIGHBORREBORN_API ASosed : public ACharacter
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnTrapPlace, ASosed*, pSosed, AFlatActor*, pTrap, const FVector&, point);   // flags 0x00D30000, parms 0x20

public:
	ASosed();
	~ASosed();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Destroyed() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* InputComponent) override;

	// The behaviors (UBehavior): the last one is the top, the one that ticks
	// Adds a behavior on top
	void PushBehavior(UBehavior* pBehavior);
	// Inserts a behavior right after pBeforeBehavior (null: as the root); false: pBeforeBehavior is not there
	bool InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pBehavior);
	// Pops and releases the top behavior (bBreak: interrupted)
	void PopBehavior(bool bBreak);
	// Interrupts (BREAK_CODE) the behaviors after pBehavior (null: all of them); the next tick pops them
	void CutBehaviors(UBehavior* pBehavior);

	// Whether the Neighbor sees the actor (ScannerComponent)
	bool IsVisibleActor(AActor* pActor);
	// Takes an object into the hand or onto the belt (dropping the one there)
	bool TakeObject(ESosedSocket Socket, AFlatActor* pObject);
	// Drops the object of a socket (pObject: only if it is that one)
	bool DoRelease(ESosedSocket Socket, AFlatActor* pObject);
	// Drops the object from whichever socket holds it
	bool DoRelease(AFlatActor* pObject);
	// The object in a socket (hand, belt), null: none
	AFlatActor* GetFlat(ESosedSocket Socket);
	// An animation notify of the Neighbor: his behaviors react to it
	void OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation);
	// A sound the Neighbor hears (UFlatStatics::PlaySound): his behaviors react to it
	void Listen(const FSound& Sound, const FVector& Location, AFlatActor* pActor);

	// The tasks of what he saw and heard, the most urgent list first (m_ScanTasks; he hunts through them, idle he
	// goes through them between his house tasks):
	//   0 what he hears or sees move now (one at a time), a flashlight on in the player's hands
	//   1 where the player was lost (a camera, the door, the hiding places)
	//   2 the doors the player came through while chased: a bucket set on them
	//   3 footprints
	//   4 the doors that changed (the ones the player went through most first)
	//   5 the other changes he sees
	//   6 the lights and switches changed (a switch: the light it feeds)
	// The first task of the first list that has one
	FScanTask* GetFirstScanTask();
	// A task to the front of a list (list 0 holds one)
	void AddScanTask(int32 nList, const FScanTask& Task);
	// A task to the end of a list
	void AddScanTaskBack(int32 nList, const FScanTask& Task);
	// Whether an object is in a task, list 0 aside (no object: yes)
	bool HasScanTask(AFlatActor* pObject);
	void RemoveScanTask(FScanTask* pTask);
	// The object is gone: out of the tasks; the behaviors hear of it
	void RemoveScanTasks(AFlatActor* pObject);
	// Whether a change is not near a task (300); near a task of list 5, that task's place is set to half the difference
	bool CheckScanResult(const FScanResult& Result);
	// The changes he sees this tick into the lists; the behaviors hear of it
	void AddScanResults(const TArray<FScanResult>& Results);
	// The first task started under a behavior (the task, null: none): checked, a camera put up or a bucket set
	FScanTask* StartScanTask(UBehavior* pParent);
	// In glue (AGlue): a third of the speed
	void SetGlue(bool bGlue);
	// The glue can be thrown: its delay is over, the player far enough
	bool CanThrowGlue();
	// The player hides at a place (AHuman::Hide, AHuman::CupboardHide): whether the Neighbor saw where
	void NotifyHide(AActor* pPlace);
	// The navigation query filter of the Neighbor's nav data: the dynamic one (doors count) or the static one
	// The query filter of a mode: 0 static, 1 dynamic, 3 with the traps, others through everything
	FSharedConstNavQueryFilter CreateQueryFilter(uint8 nMode);
	// The box of his house
	UBoxComponent* GetHome() const { return Home; }
	// The point on the navigation mesh below a location (the floor under it)
	bool ProjectPoint(const FVector& vPoint, FVector& vResult);
	// Back to the start of the level (bound to the game mode's level restore)
	void Rebuild();
	// The zone of the player (0: not seen, 1 green, 2 yellow, 3 red) with the head turned by HeadRotation (bAround: in
	// any direction); a seen player resets m_fUnseenTime
	uint8 CalcHumanZone(const FRotator& HeadRotation, bool bAround);
	// The player is close enough to be caught
	bool CheckCatch();
	// Asleep: no collision with the world, the pawns and the physics bodies, and blind (m_bCanSee)
	void SetSleep(bool bSleep);
	// The walk speed by ESpeedCharacter (a third of it in glue)
	void SetSpeed(ESpeedCharacter eSpeed);
	// The anim blueprint back (after a single animation)
	void ResetAnimation();

	// Turns to a location (the yaw only)
	void RotateTo(const FVector& vLocation);
	// Sets the yaw
	void SetAngle(float fYaw);
	// Nothing in the way to the player (a sweep of his capsule, a little lower), the player not in a no visible volume
	// and on the navigation
	bool IsTargetReachable();


	// The Neighbor (found by FindSosed; checked in BeginPlay)
	static ASosed* m_pThis;
	// The tutorial is skipped (SkipTutorial)
	static bool m_bSkipTutorial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSosedTraps TrapsClasses;   // 0x7A0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSosedAnimations Animations;   // 0x7E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FHeadData Head;   // 0x8A8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bDebugBehavior : 1;   // 0x8D4 mask 0x1

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bDebugLocation : 1;   // 0x8D4 mask 0x2

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bRenderScanner : 1;   // 0x8D4 mask 0x4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bRenderPath : 1;   // 0x8D4 mask 0x8

	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnTrapPlace TrapPlaceEvent;   // 0x8D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSosedSounds Sounds;   // 0x8E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FProtoData ProtoData;   // 0x910

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRunningData RunningData;   // 0x948

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x9D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UScannerComponent* ScannerComponent;   // 0x9E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fStealUp;   // 0x9E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fWalk;   // 0x9EC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fRun;   // 0x9F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpeedCharacter m_eIdleSpeed;   // 0x9F4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpeedCharacter m_eHuntSpeed;   // 0x9F5

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpeedCharacter m_eAttackSpeed;   // 0x9F6

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOnOffLight;   // 0x9F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOnOffGenerator;   // 0x9FC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOpenCloseDoor;   // 0xA00

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOnOffTV;   // 0xA04

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOpenCloseTrap;   // 0xA08

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamInOutStand;   // 0xA0C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FDemoTask> m_DemoTasks;   // 0xA10

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AElectric* m_pGeneralGenerator;   // 0xA20

	// The delay between two glue throws (after the player went out of reach), the distance it can be thrown from
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamDelayThrowGlue;   // 0xA28

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamMinDistanceThrowGlue;   // 0xA2C

protected:
	// The Neighbor's house (set by the blueprint): he minds the player and the objects only in there
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Home;   // 0xA30

public:
	AHuman* m_pHuman;   // 0xA38
	// Where the player was when last seen: 0 not seen, 1 green, 2 yellow, 3 red (the Head distances)
	uint8 m_nHumanZone;   // 0xA40
	// The scanner reports the player
	uint8 m_bVisibleHuman : 1;   // 0xA41 mask 0x1
	uint8 m_bSleep : 1;   // 0xA41 mask 0x2
	// In glue (AGlue)
	uint8 m_bGlue : 1;   // 0xA41 mask 0x4
	// Time left before the player is lost (attacking)
	float m_fSeeTime;   // 0xA44
	// The player's transform when last seen
	FTransform m_HumanTransform;   // 0xA50
	ENeighborState m_eState;   // 0xA80
	// The loudness of the changes seen while idle (1: he hunts)
	float m_fAlarm;   // 0xA84
	// The control points of the level (UBehHunt)
	TArray<AControlPoint*> m_ControlPoints;   // 0xA88
	// The changes seen this tick
	TArray<FScanResult> m_Noises;   // 0xA98
	// Time left while objects flying do not count as changes (he pushed one: UBehPushActor)
	float m_fFlyingDelay;   // 0xAA8
	FHeardSound m_HeardSound;   // 0xAB0
	// What the head looks at (null: straight ahead)
	AActor* m_pHeadSeeObject;   // 0xAD8
	// The speed set (SetSpeed)
	ESpeedCharacter m_eSpeed;   // 0xAE0
	// Time left before the next glue throw
	float m_fThrowGlue;   // 0xAE4

private:
	// UBehLookAround breaks the behaviors off down to itself when he sees the player
	friend class UBehLookAround;
	// UBehAttack interrupts the walk to the player when it can cut him off
	friend class UBehAttack;

	UPROPERTY()
	TArray<UBehavior*> m_Behaviors;   // 0xAE8

public:
	// The tasks of what he saw and heard
	TArray<FScanTask> m_ScanTasks[7];   // 0xAF8
	// Time since the player was last seen (CalcHumanZone)
	float m_fUnseenTime;   // 0xB68
	FOnSeeHuman OnSeeHuman;   // 0xB70
	// The player out of his sight (attacking: the time left ran out)
	FSimpleMulticastDelegate OnLostHuman;   // 0xBE0
	// 0xC50: never used
	TArray<AActor*> m_Unused;   // 0xC50
	// The head rotation the player's visibility was sampled at, and the current one
	FRotator m_rHeadFrom;   // 0xC60
	FRotator m_rHeadTo;   // 0xC6C
	// The best zone seen while the head turned
	uint8 m_nHeadZone;   // 0xC78
	// Not asleep
	bool m_bCanSee;   // 0xC79
	// 0xC7C: never used
	uint8 Pad_C7C[0x4];
	// Time since the last footstep sound
	float m_fStepTime;   // 0xC80
	TArray<FSosedDoor> m_Doors;   // 0xC88
	// The objects carried (TakeObject)
	TMap<ESosedSocket, AFlatActor*> m_Objects;   // 0xC98
	FVector m_vStartLocation;   // 0xCE8
	// Where a walk (UBehMoveLow) left him short of a point: the next walk does the last steps first (UBehMoveForced)
	// while he is still there
	bool m_bLowMove;   // 0xCF4
	FVector m_vLowMove;   // 0xCF8
	// The zone of the player when he hid (NotifyHide), used while he hides
	uint8 m_nHideZone;   // 0xD04
	// Blinded by something thrown at him: 0 - 1
	float m_fBlind;   // 0xD08
	bool m_bCloseDoors;   // 0xD0C
	// 0: not blind, 1: going blind, 2: blind (m_fBlindTime), 3: recovering
	int32 m_nBlindState;   // 0xD10
	float m_fBlindTime;   // 0xD14
	// 0xD18 - 0xD20: never used
	uint8 Pad_D18[0x8];


public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void CreateCamera(AVideoCamera*& Camera);   // flags 0x08420800, parms 0x8

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void CreateHolderCamera(AActor*& HolderCamera);   // flags 0x08420800, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static ASosed* FindSosed();   // flags 0x04022401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehavior* GetBehavior();   // flags 0x04020401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	float GetBlind();   // flags 0x04020401, parms 0x4

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	FRotator GetHeadRotator() const;   // flags 0x54820401, parms 0xC

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	AActor* GetHeadSeeObject() const { return m_pHeadSeeObject; }   // flags 0x54020401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	FVector GetSpeed();   // flags 0x04820401, parms 0xC

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	ENeighborState GetState() const { return m_eState; }   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static bool IsSkipTutorial() { return m_bSkipTutorial; }   // flags 0x04022401, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsVisibleHuman() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void OnAnimationStep();   // flags 0x04020401, parms 0x0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeState(ENeighborState State);   // flags 0x08020800, parms 0x1

private:
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);   // flags 0x00C40401, parms 0xB0

	UFUNCTION()
	void OnSeePawn(APawn* pOtherPawn);   // flags 0x00040401, parms 0x8

public:
	// Throws glue at the player (the blueprint)
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnThrowGlue(AHuman* Human);   // flags 0x08020800, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetState(ENeighborState State);   // flags 0x04020401, parms 0x1

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void SetTrap(FVector Pos, ATrap*& Trap);   // flags 0x08C20800, parms 0x18

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static void SkipTutorial(bool Skip);   // flags 0x04022401, parms 0x1
};
