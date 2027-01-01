// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Framework/JSON.h"
#include "GameFramework/Character.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Human/HumanHelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "UMG/Inventory.h"
#include "Human.generated.h"

class AActor;
class ABed;
class ACupboard;
class ADoor;
class AFlatActor;
class AFlour;
class ALadder;
class ALock;
class ALockpick;
class APlayerController;
class APoint;
class APostProcessVolume;
class ASosed;
class ATeleportScene;
class ATomato;
class ATrap;
class AWindow;
class UAudioComponent;
class UBoxComponent;
class UCameraComponent;
class UInputComponent;
class UInventory;
class UMaterial;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class USceneComponent;
class USoundCue;
class USpringArmComponent;
struct FBananaStruct;

UENUM(BlueprintType)
enum EHandsState
{
	HS_EMPTY UMETA(DisplayName = "Empty"),
	HS_START_DRAG UMETA(DisplayName = "StartDrag"),
	HS_CATCH UMETA(DisplayName = "Catch"),
	HS_HOLD UMETA(DisplayName = "Hold"),
	HS_SWEEP UMETA(DisplayName = "Sweep"),
	HS_START_THROW UMETA(DisplayName = "StartThrow"),
	HS_THROW UMETA(DisplayName = "Throw"),
	HS_START_CHANGE UMETA(DisplayName = "StartChange"),
	HS_CHANGE UMETA(DisplayName = "Change"),
	HS_WAIT_CHANGE UMETA(DisplayName = "WaitChange"),
	HS_END_CHANGE UMETA(DisplayName = "EndChange"),
	HS_APPLY UMETA(DisplayName = "Apply"),
	HS_FAST_THROW UMETA(DisplayName = "FastThrow"),
};

UENUM(BlueprintType)
enum EHumanEvent
{
	HE_ThroughPortal UMETA(DisplayName = "ThroughPortal"),
};

enum EHumanState
{
	ES_NORMAL,
	ES_MANTRAP,
	ES_CUPBOARD,
	ES_DEATH,
	ES_SLIDEBANANA,
	ES_STUN,
	ES_LADDER,
	ES_PEEP,
	ES_WINDOW,
	ES_EVADE,
	ES_UNDERBED,
};

USTRUCT()
struct FFearParams
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fear")
	UMaterial* PostProcessMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fear")
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fear")
	float MaxDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fear")
	float DoorFear;

	float m_fCurValue;
	FRotator TgrRotation;
	FRotator CurRotation;
	FVector TgrLocation;
	float cameraTimer;
	float curSound;
	ADoor* m_pOverlapDoor;
	bool m_bEnable;

	FFearParams()
	{
		PostProcessMaterial = nullptr;
		MinDistance = 400.0f;
		MaxDistance = 800.0f;
		DoorFear = 0.3f;
		m_fCurValue = 0.0f;
		cameraTimer = -1.0f;
		curSound = 0.0f;
		m_pOverlapDoor = nullptr;
		m_bEnable = true;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API AHuman : public ACharacter
{
	GENERATED_BODY()

public:
	AHuman();
	DECLARE_MULTICAST_DELEGATE_OneParam(FInputEvent, bool*);
	DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnApplyKey, ALockpick*, ALock*, bool);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHumanEvent, TEnumAsByte<EHumanEvent>, type);

	UFUNCTION(BlueprintImplementableEvent, Category = "Human")
	void EventSlippingOnBanana();

	UFUNCTION(BlueprintImplementableEvent, Category = "Human")
	void InTrap();

	UFUNCTION(BlueprintImplementableEvent, Category = "Human")
	void OutTrap();

	UFUNCTION(BlueprintImplementableEvent, Category = "Human")
	void OnRefreshGameData();

	UFUNCTION(BlueprintPure, Category = "Human")
	EHandsState GetHandsState() const;

	UFUNCTION(BlueprintCallable, Category = "Human")
	void SetHandsState(EHandsState NewState);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void ChangeHandsState(EHandsState OldState, EHandsState NewState);

	UFUNCTION(BlueprintPure, Category = "Human")
	AFlatActor* GetDragObject() const;

	UBoxComponent* GetHomeBox() { return Home; }

	UFUNCTION(BlueprintImplementableEvent, Category = "Human")
	void OnPowerThrowDone();

	UFUNCTION(BlueprintImplementableEvent, Category = "Human")
	void WidgetKeyHole(float Alpha, bool Visible);

	UFUNCTION(BlueprintImplementableEvent, Category = "Human", meta = (DisplayName = "OnLoad"))
	void OnLoad(const FJSON JsonGlobal, const FJSON JsonLocal);

	UFUNCTION(BlueprintImplementableEvent, Category = "Human", meta = (DisplayName = "OnPostLoad"))
	void OnPostLoad();

	UFUNCTION(BlueprintImplementableEvent, Category = "Human", meta = (DisplayName = "OnSave"))
	void OnSave(FJSON JsonGlobal, FJSON JsonLocal) const;

	UFUNCTION(BlueprintImplementableEvent, Category = "Human", meta = (DisplayName = "OnDoubleJump"))
	void OnDoubleJump();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	float PassiveDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	float ActiveDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USoundCue* DieSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UAudioComponent* AudioComponent1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UAudioComponent* AudioComponent2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UAudioComponent* AudioComponent3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	FSound RunStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "Fear Params"))
	FFearParams m_FearParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	FSound CrouchStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	FSound WalkStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USoundCue* SosedNearSound1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USoundCue* SosedNearSound2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USoundCue* SosedNearSound3;

	UPROPERTY(BlueprintAssignable)
	FHumanEvent OnHumanEvent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USceneComponent* BodyPointForScanner;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USceneComponent* LegsPointForScanner;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UPointLightComponent* EmissionLight;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "Home"))
	UBoxComponent* Home;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Speed", meta = (DisplayName = "Walk"))
	float m_fWalkSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Speed", meta = (DisplayName = "Run"))
	float m_fRunSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "ThrowPower"))
	float m_fThrowPower;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "EvadeParams"))
	FEvadeParams m_EvadeParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "InvisibilityParams"))
	FInvisibilityParams m_InvisibilityParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "EmissionParams"))
	FEmissionParams m_EmissionParams;

	FDoubleJumpParams m_DoubleJumpParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human", meta = (DisplayName = "PowerThrowParams"))
	FPowerThrowParams m_PowerThrowParams;

	virtual ~AHuman() override;
	virtual void BeginPlay() override;
	virtual void Tick(float Param) override;
	virtual void SetupPlayerInputComponent(UInputComponent* pInputComponent) override;
	void Load(const FJsonObject* pJsonObject, const TSharedPtr<FJsonObject>* pJsonMap);
	void LoadPost();

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsLoad"))
	bool IsLoad() const { return m_bLoad; }

	void Save(FJsonObject* pJsonObject, FJsonObject* pJsonMap) const;
	void Mantrap(ATrap* pTrap);
	bool IsRun() const { return runButton; }
	void SetSlippingToBanana(float fTime, AActor* pObjectBanana);
	void SelectInventoryItem(UInventory::ESlots NumSlot);
	void ThrowInventoryItem(AFlatActor* pTarget);
	void PutObjectInHandle(AFlatActor* pObject);

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "GetHoldingItem"))
	AFlatActor* GetHoldingItem();

	FVector GetCameraPosition() const;
	FRotator GetCameraRotation() const;
	ESpeedCharacter GetSpeed() const { return m_eSpeed; }

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "SetSpeed"))
	void SetSpeed(ESpeedCharacter Speed);

	bool IsGlue() const { return m_bGlue; }
	void SetGlue(bool bGlue);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsHandsDropped"))
	bool IsHandsDropped() const { return m_bHandsDrop; }

	void SetHandsDropped(bool bDropped);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsSetFootPrintsFlour"))
	bool IsPutFootPrintsFlour() const;

	void SetFlour(AFlour* pFlour);
	void NeighborOverlapDoor(ADoor* pDoor);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsEvade"))
	bool IsEvade() const { return m_bEvade; }

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "SetEvade"))
	void SetEvade(bool Evade);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsDoubleJump"))
	bool IsDoubleJump() const { return m_bDoubleJump; }

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "SetDoubleJump"))
	void SetDoubleJump(bool DoubleJump);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsInvisibility"))
	bool IsInvisibility() const { return m_bInvisibility; }

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "SetInvisibility"))
	void SetInvisibility(bool Invisibility);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsPowerThrow"))
	bool IsPowerThrow() const { return m_bPowerThrow; }

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "SetPowerThrow"))
	void SetPowerThrow(bool PowerThrow);

	UFUNCTION(BlueprintPure, Category = "Human", meta = (DisplayName = "IsEmision"))
	bool IsEmission() const { return m_bEmission; }

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "SetEmission"))
	void SetEmission(bool Emission);

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "GetInventory"))
	UInventory* GetInventory();

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "OverlapLadder"))
	void OverlapLadder(ALadder* Ladder);

	void SetTeleport(ATeleportScene* pTeleportScene);

	UFUNCTION(BlueprintCallable, Category = "Human", meta = (DisplayName = "FearOvercome"))
	void FearOvercome(const FName& Scene);

	void Cupboard(ACupboard* pCupboard);
	void UnderBed(ABed* pBed);
	void Die();
	void Die(const FVector& deathReason);
	bool IsDied();
	void Refresh();
	void ResetState();
	ACupboard* GetCupboard();
	AFlatActor* GetHideObject();
	bool IsCrossPoint(const FVector& point);
	bool IsCrossPoint(APoint* pPoint);
	void Tomate(ATomato* pTomato);
	void Bucket(float time);
	void Stun(float time);
	bool IsPointInScreen(const FVector& location, AActor* pIgnoredActor);
	void Peep(ADoor* pDoor);
	void Unpeep(bool fast);
	void Window(AWindow* pWindow);
	void SetFearEnabled(bool _fearEnabled);

private:
	float CalcVisibled(const FVector& fromPoint, const FVector& direction, float distance, float maxAngleWidth, float maxAngleHeight, TArray<AActor*>* pIgnoredActors, bool targetView);

public:
	float CalcVisibled(const FVector& fromPoint, float distance, TArray<AActor*>* pIgnoredActors);
	float CalcVisibled(const FVector& fromPoint, const FVector& direction, float distance, float maxAngleWidth, float maxAngleHeight, TArray<AActor*>* pIgnoredActors);
	APlayerController* GetPlayerController();
	void SetFixCamera(bool enable, int32 index, float delta);

	UFUNCTION(BlueprintCallable, Category = "Human")
	static AHuman* FindHuman();
	EHumanState GetState() const { return m_eState; }
	ABed* GetUnderBed() const { return m_UnderBedStruct.m_pBed; }
	const FLadder& GetLadderData() const { return ladder; }
	ALadder* GetLadder() const { return m_pLadder; }
	bool IsInvisibilityForScanner() const { return m_bInvisibility && m_InvisibilityParams.m_fTimeNotMove < m_InvisibilityParams.m_fTimerNotMove; }

	bool IsHome() const;
	FOnApplyKey OnApplyKey;
	struct FGui
	{
		float dropHoldTime;
	};

private:
	FGui gui;
	FMantrap mantrap;
	FCamera camera;
	FCupboard cupboard;
	FUnderBed m_UnderBedStruct;
	FDeath death;
	FPostMode postMode;
	FMove move;
	FLadder ladder;
	ALadder* m_pLadder;
	FPeep peep;
	FWindow window;
	bool runButton;
	bool runActive;
	float runAngle;
	float runBaseEye;
	float srcBaseEyeHeight;
	bool blockForward;
	EHumanState m_eState;
	ASosed* m_pSosed;
	FBananaStruct* m_pBananaStruct;
	EHandsState m_eHandsState;
	AFlatActor* m_pMemDragObject;

	UInventory::ESlots m_eNewSelectSlot;

	ESpeedCharacter m_eSpeed;
	float m_fTimerHoldAction;
	AFlour* m_pFlour;
	bool m_bGlue;
	bool m_bHandsDrop;
	bool m_bLoad;

	UPROPERTY()
	ATeleportScene* m_pTeleportScene;

	TArray<FName> m_FearOvercome;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Skills", meta = (DisplayName = "Evade"))
	bool m_bEvade;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Skills", meta = (DisplayName = "DoubleJump"))
	bool m_bDoubleJump;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Skills", meta = (DisplayName = "Invisibility"))
	bool m_bInvisibility;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Skills", meta = (DisplayName = "PowerThrow"))
	bool m_bPowerThrow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human|Skills", meta = (DisplayName = "Emission"))
	bool m_bEmission;


private:
	float stunTimer;
	FVector fixCameraDelta;
	FVector fixCurCamera;
	bool fixCamera[3];

	UPROPERTY(Transient)
	UMaterialInstanceDynamic* PostProcessFearDynamic;

	UPROPERTY(Transient)
	APostProcessVolume* EyePostProcessVolume;

	bool CastForFlat(FHitResult& hitResult, bool withHold);
	void Shake();

	// parts of Tick
	FORCEINLINE void TickHoldAction();
	FORCEINLINE void TickFear(float DeltaTime);
	FORCEINLINE void TickRun(float DeltaTime);
	FORCEINLINE void TickWindow(float DeltaTime);
	FORCEINLINE void TickPeep(float DeltaTime);
	FORCEINLINE void TickCupboard(float DeltaTime);
	FORCEINLINE void TickUnderBed(float DeltaTime);

	void InputFrontEnd();
	void InputMoveFront(float val);
	void InputMoveRight(float val);
	void InputTurnX(float x);
	void InputTurnY(float y);
	void InputJump();
	void InputActionStart();
	void InputActionEnd();
	void InputDropStart();
	void InputDropEnd();
	void InputApplyEnd();
	void InputApplyStart();
	void InputSlot1();
	void InputSlot2();
	void InputSlot3();
	void InputSlot4();
	void InputRunStart();
	void InputRunEnd();
	void InputCrouch();
	static AHuman* m_pThis;
};
