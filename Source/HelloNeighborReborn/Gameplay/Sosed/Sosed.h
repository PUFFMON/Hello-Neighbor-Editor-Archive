// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Character.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "Sosed.generated.h"

class AActor;
class AControlPoint;
class ADoor;
class AElectric;
class AFlashlight;
class AFlatActor;
class AHuman;
class ANavigationData;
class APawn;
class ATrap;
class AVideoCamera;
class UAnimInstance;
class UAnimNotify;
class UAnimSequenceBase;
class UAnimationAsset;
class UAudioComponent;
class UBehavior;
class UBoxComponent;
class UPrimitiveComponent;
class UScannerComponent;
class USoundCue;
struct UNeighborTask;

UENUM(BlueprintType)
enum class ENeighborState : uint8
{
	NS_IDLE UMETA(DisplayName = "Idle"),
	NS_HUNT UMETA(DisplayName = "Hunt"),
	NS_ATTACK UMETA(DisplayName = "Attack"),
	NS_DEMO UMETA(DisplayName = "Demo"),
	NS_TUTORIAL UMETA(DisplayName = "Tutorial"),
};

USTRUCT()
struct FHeadData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float GreenDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float YellowDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float RedDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float AngleWidth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float AngleHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float LoudDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float SilentDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Head")
	float ConcentrateTime;

	FRotator m_Rotator;

	FHeadData()
	{
		YellowDistance = 5000.0f;
		RedDistance = 4000.0f;
		LoudDistance = 500.0f;
		SilentDistance = 200.0f;
		ConcentrateTime = 2.0f;
		m_Rotator = FRotator::ZeroRotator;
	}
};

USTRUCT()
struct FSosedAnimations
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	TSubclassOf<UAnimInstance> BaseBlueprintClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* OpenDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* PushActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Fall;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* PlayerInHome;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* JumpStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* JumpLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* JumpEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Choke;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Training1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Training2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* PourFlowers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* FloorAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* FloorMove;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* FloorStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* OpenDoubleDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* BedLookStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* BedLookTake;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* BedLook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* KnockDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* SlipAndFall;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Slipping;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* LookAround;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* CountTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* WindowCheck;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Afraid;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* FinalUnderBed;

};

USTRUCT()
struct FSosedSounds
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	USoundCue* Toilet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	USoundCue* Sleep;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	USoundCue* Drink;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	USoundCue* SwearSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	USoundCue* StepSound;

};

enum class E_BLIND
{
	EB_NONE,
	EB_UPPING,
	EB_UPPED,
	EB_DOWNING,
};

UCLASS()
class HELLONEIGHBORREBORN_API ASosed : public ACharacter
{
	GENERATED_BODY()

public:
	ASosed();
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnTrapPlace, ASosed*, pSosed, AFlatActor*, pTrap, const FVector&, point);
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnVisibleHuman, AHuman*);
	DECLARE_MULTICAST_DELEGATE(FOnLoseHuman);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FSosedAnimations Animations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FHeadData Head;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	uint8 bDebugBehavior:1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	uint8 bDebugLocation:1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	uint8 bRenderScanner:1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	uint8 bRenderPath:1;

	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnTrapPlace TrapPlaceEvent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FSosedSounds Sounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "Scanner Component"))
	UScannerComponent* ScannerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Speed", meta = (DisplayName = "StealUp"))
	float m_fStealUp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Speed", meta = (DisplayName = "Walk"))
	float m_fWalk;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Speed", meta = (DisplayName = "Run"))
	float m_fRun;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Speed", meta = (DisplayName = "Idle Speed"))
	ESpeedCharacter m_eIdleSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Speed", meta = (DisplayName = "Hunt Speed"))
	ESpeedCharacter m_eHuntSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Speed", meta = (DisplayName = "Attack Speed"))
	ESpeedCharacter m_eAttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Scanner Params", meta = (DisplayName = "On/Off Light"))
	float m_fParamOnOffLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Scanner Params", meta = (DisplayName = "On/Off Generator"))
	float m_fParamOnOffGenerator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Scanner Params", meta = (DisplayName = "Open/Close Door"))
	float m_fParamOpenCloseDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Scanner Params", meta = (DisplayName = "On/Off TV"))
	float m_fParamOnOffTV;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Scanner Params", meta = (DisplayName = "Open/Close Trap"))
	float m_fParamOpenCloseTrap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|Scanner Params", meta = (DisplayName = "In/Out Stand"))
	float m_fParamInOutStand;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed|DemoTasks", meta = (DisplayName = "Tasks"))
	TArray<FDemoTask> m_DemoTasks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "General Generator"))
	AElectric* m_pGeneralGenerator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "Delay Throw Glue"))
	float m_fParamDelayThrowGlue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "Min Distance Throw Glue"))
	float m_fParamMinDistanceThrowGlue;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "Home"))
	UBoxComponent* Home;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "Flashlight"))
	AFlashlight* Flashlight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "ScanEveryFrame"))
	int32 m_nScanEveryFrame;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed", meta = (DisplayName = "SpawnLocation"))
	TArray<FTransform> m_SpawnLocations;


public:
	virtual ~ASosed() override;
	virtual void Destroyed() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTime) override;
	void Load(const FJsonObject* pJsonObject);
	void LoadPost();
	void Save(FJsonObject* pJsonObject) const;
	void Refresh();
	void SetBlind(float _blind);
	EVisibleLevel GetHumanVisible();
	EVisibleLevel CalcHumanTargetVisible();
	void SetActorRotationYaw(float Yaw);
	FVector GetHeadLocation();
	void SetEyesOpen(bool eyesOpen);
	bool IsEyesOpened();
	void ResetAnims();
	bool TakeObject(ESosedSocket socket, AFlatActor* pObject);
	bool TakeObject(AFlatActor* pObject);
	bool DropObject(AFlatActor* pObject);
	bool DropObject(ESosedSocket socket, AFlatActor* pObject);
	AFlatActor* GetFromSocket(ESosedSocket socket);
	void CloseDoor(ADoor* pDoor);
	bool CheckHumanCatch();
	bool IsMointhExists();
	FVector GetMoint();
	void SetMoint(bool exists, const FVector& _moint);
	void PlaySound(USoundCue* pSound);
	void StopSound(USoundCue* pSound);
	void NotifyHumanHide(AFlatActor* pObject);
	void ResetHideSee();
	void ToStartLocation();
	ANavigationData* GetNavigationData();
	void PushBehavior(UBehavior* pBehavior);
	void PopBehavior(bool bDestroy);
	void DestroyBehaviorTo(UBehavior* pBehavior);
	bool InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pBehavior);
	EVisibleLevel GetVisibleLevel() const { return m_eVisibleLevel; }
	bool IsTraceCapsuleToHuman();
	void StopMove();
	void SetSpeed(ESpeedCharacter eSpeed);
	void Fall();
	const TArray<UBehavior*>& GetBehaviors() const { return m_Behaviors; }
	TArray<AControlPoint*>& GetHuntControlPoints() { return m_HuntControlPoints; }
	const TArray<AControlPoint*>& GetHuntControlPoints() const { return m_HuntControlPoints; }
	bool IsVisibleActor(const AActor* pActor) const;
	const FTransform& GetLastTransformHuman() const { return m_vLastTransformHuman; }
	void AddSuspicion(float fValue);
	void ListenSound(const FSound& Sound, const FVector& vLocation, AFlatActor* pSource);
	void RotationToPoint(const FVector& vPoint);
	void OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation);
	E_BLIND GetBlindState() const { return blindState; }
	void SetBlindState(E_BLIND eState);
	const TMap<ESosedSocket, AFlatActor*>& GetSockets() const { return sockets; }
	bool IsSleep() const { return m_bSleep; }
	void SetSleep(bool bSleep);
	bool IsGlue() const { return m_bGlue; }
	void SetGlue(bool bGlue);
	bool CanThrowGlue() const;
	void ThrowGlue(AHuman* pHuman);
	bool IsFall() const { return m_bFall; }
	void SetFall(bool bFall);
	const TArray<UNeighborTask*>& GetDeferredTasks(EGroupTask eGroup) const { return m_DeferredTasks[(int32)eGroup]; }
	TArray<UNeighborTask*>& GetDeferredTasks(EGroupTask eGroup) { return m_DeferredTasks[(int32)eGroup]; }
	const UNeighborTask* GetFreeTask();
	const UNeighborTask* GeNearTask(UBehavior* pLaunchBehavior, float fMaxDistance);
	const UNeighborTask* CreateTask(UBehavior* pLaunchBehavior, const UNeighborTask* pLaunchTask);
	void RemoveTask(const UNeighborTask* pTask);
	void ClearGroupTasks(EGroupTask eGroup);
	void AddTask(EGroupTask eGroup, UNeighborTask* pTask);
	void InsertTask(EGroupTask eGroup, UNeighborTask* pTask);
	bool IsDublicateObject(const AFlatActor* pObject) const;
	bool IsAddObject(const FScanResult& Object);
	void VisibleChangeObjects(const TArray<FScanResult>& ModifiedObjects);
	void AddForTestInfo(const FScanResult& Object);
	bool ProjectPointToNavigation(const FVector& vPoint, FVector& vResult);
	bool IsIgnoreMovingObject() const { return (0.0f < m_fTimeIgnoreMovingObject); }
	void SetTimeIgnoreMovingObject(float fTime);

	UBoxComponent* GetHomeBox() { return Home; }

	void DestroyActor(const AFlatActor* pActor);
	AFlashlight* GetFlashlight() const { return Flashlight; }
	int32 GetScanEveryFrame() const { return m_nScanEveryFrame; }

private:
	UFUNCTION()
	void OnSeePawn(APawn* pOtherPawn);

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	bool IsIlluminatedHuman() const;
	static ASosed* m_pThis;
	AHuman* m_pHuman;
	EVisibleLevel m_eVisibleLevel;
	uint8 m_bVisibleHuman:1;
	uint8 m_bSleep:1;
	uint8 m_bGlue:1;
	uint8 m_bFall:1;
	uint8 m_bHoldPlayer;
	float m_fTimerCheckVisibleHuman;
	FTransform m_vLastTransformHuman;
	ENeighborState m_eState;
	float m_fSuspicion;
	TArray<AControlPoint*> m_HuntControlPoints;
	TArray<FScanResult> m_ModifiedObjects;
	float m_fTimeIgnoreMovingObject;
	FListenSound m_LastListenSound;
	AActor* m_pHeadSeeObject;
	ESpeedCharacter m_eSpeed;
	float m_fTimerThrowGlue;
	int32 m_nCounterFrame;

	UPROPERTY()
	TArray<UBehavior*> m_Behaviors;

	TArray<UNeighborTask*> m_DeferredTasks[8];
	float m_fTimerNoSeeHuman;

public:
	UFUNCTION(BlueprintPure, Category = "Sosed")
	bool IsVisibleHuman() const;

	UFUNCTION(BlueprintCallable, Category = "Sosed")
	static ASosed* FindSosed();

	UFUNCTION(BlueprintPure, Category = "Sosed|Head")
	FRotator GetHeadRotator() const;

	UFUNCTION(BlueprintPure, Category = "Sosed")
	AActor* GetHeadSeeObject() const { return m_pHeadSeeObject; }

	void SetHeadSeeObject(AActor* pActor);

	UFUNCTION(BlueprintCallable, Category = "Sosed")
	FVector GetSpeed();

	UFUNCTION(BlueprintCallable, Category = "Sosed")
	void OnAnimationStep();

	UFUNCTION(BlueprintCallable, Category = "Sosed")
	UBehavior* GetBehavior();

	UFUNCTION(BlueprintCallable, Category = "Sosed")
	float GetBlind();

	UFUNCTION(BlueprintPure, Category = "Sosed")
	ENeighborState GetState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "Sosed")
	void SetState(ENeighborState State);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void OnChangeState(ENeighborState State);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void SetTrap(FVector Pos, ATrap*& Trap);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void CreateCamera(AVideoCamera*& Camera);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void CreateHolderCamera(AActor*& HolderCamera);

	UFUNCTION(BlueprintImplementableEvent, Category = "Sosed", meta = (DisplayName = "OnThrowGlue"))
	void OnThrowGlue(AHuman* Human);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnRefreshGameData"))
	void OnRefreshGameData();

	FOnVisibleHuman OnVisibleHuman;
	FOnLoseHuman OnLoseHuman;
	struct FHead
	{
		TArray<FRotator> rotationsStack;
		FRotator prevRotate;
		FRotator curRotate;
		EVisibleLevel humanVisible;
		bool eyesOpen;
	};

private:
	FHead head;

public:
	struct FCloseDoorSlot
	{
		ADoor* pDoor;
		bool entered;
		float delta;
		float enterTime;
	};

private:
	float lastStepTime;
	TArray<FCloseDoorSlot> closeDoors;
	TMap<ESosedSocket, AFlatActor*> sockets;
	FVector startLocation;
	bool mointExists;
	FVector moint;
	EVisibleLevel seeHideLevel;
	float blind;
	bool closeDoorsEnable;
	E_BLIND blindState;
	float blindTimer;
	EVisibleLevel CalcHumanVisible(const FRotator& headRotation, bool targetView);

public:
	UFUNCTION(BlueprintCallable, Category = "HelloNeighbor")
	static bool IsSkipTutorial();

	UFUNCTION(BlueprintCallable, Category = "HelloNeighborGameMode", meta = (DisplayName = "SkipTutorial"))
	static void SkipTutorial(bool Skip);
};
