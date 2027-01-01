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

DECLARE_MULTICAST_DELEGATE_OneParam(FOnSeeHuman, AHuman*);

struct FHeardSound
{
	AActor* pActor;
	FVector Location;
	float Time;
	FSound Sound;

	FHeardSound(AActor* InActor, const FVector& InLocation, const FSound& InSound, float InTime);
	FHeardSound();
};

struct FSosedDoor
{
	ADoor* pDoor;
	bool bPassed;
	float fDistance;
	uint8 Pad_10[0x8];
};

UCLASS()
class HELLONEIGHBORREBORN_API ASosed : public ACharacter
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnTrapPlace, ASosed*, pSosed, AFlatActor*, pTrap, const FVector&, point);

public:
	ASosed();
	~ASosed();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Destroyed() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* InputComponent) override;

	void PushBehavior(UBehavior* pBehavior);
	bool InsertBehavior(UBehavior* pBeforeBehavior, UBehavior* pBehavior);
	void PopBehavior(bool bBreak);
	void CutBehaviors(UBehavior* pBehavior);

	bool IsVisibleActor(AActor* pActor);
	bool TakeObject(ESosedSocket Socket, AFlatActor* pObject);
	bool DoRelease(ESosedSocket Socket, AFlatActor* pObject);
	bool DoRelease(AFlatActor* pObject);
	AFlatActor* GetFlat(ESosedSocket Socket);
	void OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation);
	void Listen(const FSound& Sound, const FVector& Location, AFlatActor* pActor);

	FScanTask* GetFirstScanTask();
	void AddScanTask(int32 nList, const FScanTask& Task);
	void AddScanTaskBack(int32 nList, const FScanTask& Task);
	bool HasScanTask(AFlatActor* pObject);
	void RemoveScanTask(FScanTask* pTask);
	void RemoveScanTasks(AFlatActor* pObject);
	bool CheckScanResult(const FScanResult& Result);
	void AddScanResults(const TArray<FScanResult>& Results);
	FScanTask* StartScanTask(UBehavior* pParent);
	void NotifyHide(AActor* pPlace);
	FSharedConstNavQueryFilter CreateQueryFilter(uint8 nMode);
	bool ProjectPoint(const FVector& vPoint, FVector& vResult);
	bool CanReachTaskLocation(const FVector& Location);
	FSharedConstNavQueryFilter CreateHouseQueryFilter();
	void Rebuild();
	uint8 CalcHumanZone(const FRotator& HeadRotation, bool bAround);
	bool CheckCatch();
	void SetSleep(bool bSleep);
	void SetSpeed(ESpeedCharacter eSpeed);
	void ResetAnimation();

	void RotateTo(const FVector& vLocation);
	void SetAngle(float fYaw);
	bool IsTargetReachable();
	float m_fDirectChaseRetryTime = 0.0f;

	static TWeakObjectPtr<ASosed> m_pThis;
	static bool m_bSkipTutorial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSosedTraps TrapsClasses;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSosedAnimations Animations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FHeadData Head;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bDebugBehavior : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bDebugLocation : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bRenderScanner : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bRenderPath : 1;

	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnTrapPlace TrapPlaceEvent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSosedSounds Sounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FProtoData ProtoData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRunningData RunningData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UScannerComponent* ScannerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fStealUp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fWalk;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fRun;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpeedCharacter m_eIdleSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpeedCharacter m_eHuntSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpeedCharacter m_eAttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOnOffLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOnOffGenerator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOpenCloseDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOnOffTV;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamOpenCloseTrap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fParamInOutStand;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FDemoTask> m_DemoTasks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AElectric* m_pGeneralGenerator;

public:
public:
	AHuman* m_pHuman;
	uint8 m_nHumanZone;
	uint8 m_bVisibleHuman : 1;
	uint8 m_bSleep : 1;
	float m_fSeeTime;
	FTransform m_HumanTransform;
	ENeighborState m_eState;
	float m_fAlarm;
	TArray<AControlPoint*> m_ControlPoints;
	TArray<FScanResult> m_Noises;
	float m_fFlyingDelay;
	FHeardSound m_HeardSound;
	AActor* m_pHeadSeeObject;
	ESpeedCharacter m_eSpeed;

private:
	friend class UBehLookAround;
	friend class UBehAttack;

	UPROPERTY()
	TArray<UBehavior*> m_Behaviors;

public:
	TArray<FScanTask> m_ScanTasks[7];
	float m_fUnseenTime;
	FOnSeeHuman OnSeeHuman;
	FSimpleMulticastDelegate OnLostHuman;
	TArray<AActor*> m_Unused;
	FRotator m_rHeadFrom;
	FRotator m_rHeadTo;
	uint8 m_nHeadZone;
	bool m_bCanSee;
	uint8 Pad_C7C[0x4];
	float m_fStepTime;
	float m_fBulletStun = 0.0f;
	double m_dAfraidTime = -100.0;
	TArray<FSosedDoor> m_Doors;
	TMap<ESosedSocket, AFlatActor*> m_Objects;
	FVector m_vStartLocation;
	bool m_bLowMove;
	FVector m_vLowMove;
	uint8 m_nHideZone;
	float m_fBlind;
	bool m_bCloseDoors;
	int32 m_nBlindState;
	float m_fBlindTime;
	uint8 Pad_D18[0x8];

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void CreateCamera(AVideoCamera*& Camera);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void CreateHolderCamera(AActor*& HolderCamera);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static ASosed* FindSosed();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehavior* GetBehavior();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	float GetBlind();

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	FRotator GetHeadRotator() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	AActor* GetHeadSeeObject() const { return m_pHeadSeeObject; }

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	FVector GetSpeed();

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	ENeighborState GetState() const { return m_eState; }

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static bool IsSkipTutorial() { return m_bSkipTutorial; }

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsVisibleHuman() const;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void OnAnimationStep();

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeState(ENeighborState State);

private:
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OnSeePawn(APawn* pOtherPawn);

public:

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetState(ENeighborState State);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void SetTrap(FVector Pos, ATrap*& Trap);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static void SkipTutorial(bool Skip);
};
