#pragma once

#include "HNTypes.h"
#include "Human.generated.h"

class ACupboard;
class UFlashlightComponent;
class ADoor;
class AFlatActor;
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

DECLARE_MULTICAST_DELEGATE_OneParam(FHumanAction, bool&);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FHumanUseLockpick, ALockpick*, ALock*, bool);

struct FHumanSlip
{
	float Time;
	float Elapsed;
	FVector Direction;
	AActor* pCause;

	FHumanSlip(float InTime, const FVector& InDirection, AActor* InCause)
		: Time(InTime), Elapsed(0.0f), Direction(InDirection), pCause(InCause)
	{
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API AHuman : public ACharacter
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHumanEvent, EHumanEvent, type);

public:
	AHuman();
	~AHuman();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

	void Hide(AFlatActor* pPlace);
	void CupboardHide(ACupboard* pCupboard);
	void Unhide();
	void StoreObject(AFlatActor* pObject);
	FVector GetCameraLocation();
	FRotator GetCameraRotation();
	bool IsPlayerSee(const FVector& Location, AActor* pIgnore);
	void SetSlipping(float Time, AActor* pCause);
	bool IsDead();
	int32 GetState();
	ACupboard* GetCupboard();
	AFlatActor* GetHidePlace();
	void SetFear(bool bFear);
	void Die(const FVector& Location);
	void SetSpeed(uint8 nSpeed);
	void Unpeek(bool bInstant);
	void MakeTrapped(ATrap* pTrap);
	void Reborn();
	void SetFixRotation(bool bFix, int32 Axis, float Angle);
	AFlatActor* GetCurrentItem();
	APlayerController* GetPlayerController();
	bool IsCylinderInside(const FVector& vLocation);
	bool IsCylinderInside(AActor* pActor);

	static TWeakObjectPtr<AHuman> m_pThis;
	float CalcVisibility(const FVector& Location, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore, bool bAround);
	float CalcVisibility(const FVector& Location, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore);
	float CalcVisibility(const FVector& Location, float Distance, const TArray<AActor*>& Ignore);
	static bool CalcVisible(UWorld* pWorld, const FVector& Point, const FVector& Eye, const FVector& Direction, float Distance, float AngleH, float AngleV, const TArray<AActor*>& Ignore);
	static bool CalcVisible(UWorld* pWorld, const FVector& Point, const FVector& Eye, float Distance, const TArray<AActor*>* pIgnore);

private:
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
	void SelectSlot(int32 Slot);
	bool CastObject(FHitResult& OutHit, bool bHeld);
	void PeekDoor(ADoor* pDoor);
	void WindowClimb(AWindow* pWindow);
	static FRotator LerpRotation(const FRotator& A, const FRotator& B, float Alpha);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PassiveDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActiveDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* DieSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ULeftHandleComponent* LeftHandleComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInventoryComponent* InventoryComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound RunStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FFearParams FearParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound CrouchStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound WalkStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SosedNearSound1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SosedNearSound2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundCue* SosedNearSound3;

	UPROPERTY(BlueprintAssignable)
	FHumanEvent OnHumanEvent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFlashlightComponent* FlashlightComponent;

	bool m_bHome = false;
	bool m_bNeighborHome = false;

	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsHome() const { return m_bHome; }

	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsNeighborHome() const { return m_bNeighborHome; }

	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetHome(bool Home) { m_bHome = Home; }

	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetNeighborHome(bool NeighborHome) { m_bNeighborHome = NeighborHome; }

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fWalkSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fRunSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fPowerThrow;

	FHumanAction OnActionPressed;
	FHumanAction OnActionReleased;
	FHumanUseLockpick OnUseLockpick;
	float m_fThrowTime;
	AGameplayHUD* m_pHUD;
	ATrap* m_pTrap;
	TArray<float> m_JumpTimes;
	int32 m_nShake;
	float m_fShakePhase;
	float m_fShakeAmplitude;
	FRotator m_rTrapRotation;
	int32 m_nCupboardState;
	bool m_bCutsceneHidden = false;
	float m_fApplyTime = 0.0f;
	TArray<TWeakObjectPtr<AActor>> m_CutsceneHidden;
	ACupboard* m_pCupboard;
	FVector m_vCupboardLocation;
	FVector m_vCupboardMove;
	int32 m_nHideStep;
	AFlatActor* m_pHidePlace;
	FVector m_vHideStart;
	FVector m_vHideFront;
	FVector m_vHideUnder;
	float m_fHideAlpha;
	float m_fHideTime;
	float m_fHidePitch;
	int32 m_nCaughtState;
	float m_fCaughtTime;
	float m_fCaughtYawFrom;
	float m_fCaughtYawTo;
	float m_fCaughtAlpha;
	float m_fCaughtPitchFrom;
	float m_fCaughtPitchTo;
	int32 m_nEffect;
	bool m_bEffectStarted;
	float m_fEffectTime;
	FVector m_vEffectColor;
	float m_fEffectAlpha;
	FVector m_vStepLocation;
	float m_fStepDistance;
	int32 m_nLadderState;
	ALadder* m_pLadder;
	float m_fLadderInput;
	FVector m_vLadderLocation;
	FRotator m_rLadderRotation;
	float m_fLadderAlpha;
	bool m_bLadderTop;
	int32 m_nPeekState;
	bool m_bPeekFront;
	FVector m_vPeekCameraLocation;
	FRotator m_rPeekRotation;
	FVector m_vPeekCamera;
	FVector m_vPeekCameraWorld;
	ADoor* m_pPeekDoor;
	int32 m_nWindowState;
	FVector m_vWindowDirection;
	FVector m_vWindowCenter;
	float m_fWindowRadius;
	FVector m_vWindowStart;
	float m_fWindowFloor;
	FRotator m_rWindowRotation;
	float m_fWindowDistance;
	float m_fWindowAlpha;
	AWindow* m_pWindow;
	int32 m_nHideState;
	bool m_bRun;
	bool m_bRunning;
	float m_fRunPhase;
	float m_fRunEyeHeight;
	float m_fBaseEyeHeight;
	bool m_bFrontBlocked;
	ASosed* m_pSosed;
	FHumanSlip* m_pSlip;
	EHandsState m_eHandsState;
	AFlatActor* m_pMemDragObject;
	int32 m_nMemSlot;
	uint8 m_nSpeed;
	float m_fActionTime;
	float m_fHideStateTime;
	FVector m_vFixAngle;
	FVector m_vFixRotation;
	bool m_bFixAxis[3];

private:
	UPROPERTY(Transient)
	UMaterialInstanceDynamic* PostProcessFearDynamic;

public:

private:
	UPROPERTY(Transient)
	APostProcessVolume* EyePostProcessVolume;

public:

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void ChangeHandsState(EHandsState OldState, EHandsState NewState);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventSlippingOnBanana();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	static AHuman* FindHuman();
	void OnBucketFall();
	int32 m_nBucketEffect = 0;
	bool m_bBucketEffectOn = false;
	float m_fBucketEffectTime = 0.0f;
	float m_fBucketEffect[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	AFlatActor* GetDragObject() const;

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	TEnumAsByte<EHandsState> GetHandsState() const;

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void InTrap();

public:

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OutTrap();

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void RefreshGameData();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetHandsState(EHandsState NewState);
};
