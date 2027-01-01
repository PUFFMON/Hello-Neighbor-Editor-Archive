// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "GameFramework/Character.h"
#include "Human.generated.h"

class AGameplayHUD;
class AMantrap;
class APostProcessVolume;
class UFlashlightComponent;
class UInventoryComponent;
class ULeftHandleComponent;
class UMaterial;
class UMaterialInstanceDynamic;
class USoundCue;

enum EHumanMode
{
	HM_Walk,
	HM_Mantrap,
	HM_Cupboard,
	HM_Bed,
	HM_Caught,
	HM_Banana,
};

enum EBedState
{
	BS_LowerEyes,
	BS_MoveIn,
	BS_Lying,
	BS_MoveOut,
	BS_RaiseEyes,
};

struct FBananaSlip
{
	float Duration;
	float Time;
	FVector Direction;
	AActor* Banana;
};

/** The player. */
UCLASS()
class HELLONEIGHBORREBORN_API AHuman : public ACharacter
{
	GENERATED_BODY()

public:
	AHuman();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	float PassiveDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	float ActiveDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	USoundCue* DieSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	ULeftHandleComponent* LeftHandleComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UInventoryComponent* InventoryComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UFlashlightComponent* FlashlightComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	UMaterial* PostProcessMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	FSound RunStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	FSound CrouchStepSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Human")
	FSound WalkStepSound;

	// ---- Dropping and throwing
	bool bDropPressed;

	/** Always -1; left over from an older inventory. */
	int32 Unknown_584;

	/** How long the drop button is held. Less than 0.2 s puts the item down, longer throws it. */
	float DropTime;

	AGameplayHUD* GameplayHUD;

	// ---- Bear trap
	AMantrap* Mantrap;

	/** Times of the last jumps, to break free. */
	TArray<float> JumpTimes;

	int32 bShake;
	float ShakePhase;
	float ShakeAmplitude;
	FRotator ShakeRotation;

	// ---- Hiding in a cupboard
	int32 CupboardState;
	float CupboardBlend;
	AActor* Cupboard;
	FVector CupboardFrom;
	FVector CupboardTo;
	FVector CupboardInput;
	float CupboardTime;

	// ---- Lying in a bed
	EBedState BedState;
	AActor* Bed;
	FVector BedFrom;
	FVector BedTo;
	float BedEyeHeight;
	float BedOldEyeHeight;
	float BedBlend;
	float BedTime;

	// ---- Caught by the neighbour
	int32 CaughtState;
	FRotator CaughtRotation;
	float CaughtBlend;
	FVector CaughtLookAt;

	// ---- Red, blurred view after a tomato
	int32 bEyeEffect;
	bool bEyeEffectReached;
	float EyeEffectTime;
	FVector EyeColorGamma;
	float EyeDepthOfFieldScale;

	// ---- Walking, crouching, running
	int32 bCrouched;
	float StandHalfHeight;
	FVector LastStepLocation;
	float StepDistance;
	EHumanMode Mode;
	bool bWantRun;
	bool bRunning;
	float RunPhase;
	float RunEyeHeight;
	float DefaultEyeHeight;

	/** Only while slipping on a banana peel. */
	FBananaSlip* BananaSlip;


	UPROPERTY(Transient)
	UMaterialInstanceDynamic* PostProcessMaterialDynamic;

	UPROPERTY(Transient)
	APostProcessVolume* EyePostProcessVolume;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

	/** The player of the running level, or nullptr. */
	static AHuman* Get();

	/** Back to the player start. Bound to AHelloNeighborRebornGameMode::OnResetRound. */
	void ResetRound();

	/** What the player looks at within ActiveDistance. Returns false if it is not an AFlatActor. */
	bool TraceView(FHitResult& OutHit, bool bIncludeHold) const;

	/** How much of the player can be seen from a point, 0 to 0.96 in six steps. Always 0 in a cupboard, in bed or when caught. */
	float IsVisibleFrom(const FVector& Start, const FVector& Direction, float Distance, float AngleWidth, float AngleHeight, AActor* IgnoredActor) const;

	/** Stepped into a bear trap. */
	void Trap(AMantrap* NewMantrap);

	void HideInCupboard(AActor* NewCupboard);
	void LieInBed(AActor* NewBed);
	void Caught(const FVector& LookAt);
	void SlipOnBanana(float Duration, AActor* Banana);

	/** Back to normal walking. */
	void LeaveMode();

	void StandUp();
	void CrouchDown();
	void SelectSlot(int32 Slot);

	void InputTurnX(float Value);
	void InputTurnY(float Value);
	void InputMoveFront(float Value);
	void InputMoveRight(float Value);
	void InputAction();
	void InputTake();
	void InputDropPressed();
	void InputDropReleased();
	void InputApply();
	void InputJump();
	void InputRunPressed();
	void InputRunReleased();
	void InputCrouch();
	void InputSlot1();
	void InputSlot2();
	void InputSlot3();
	void InputSlot4();

private:
	void AddWalkInput(float YawOffset, float Value);
	void TurnFlashlight();
	void SetViewRoll(float Roll);
	bool IsRunningForward() const;

	void TickShake(float DeltaSeconds);
	void TickRun(float DeltaSeconds);
	void TickCupboard(float DeltaSeconds);
	void TickBed(float DeltaSeconds);
	void TickCaught(float DeltaSeconds);
	void TickBanana(float DeltaSeconds);
	void TickEyeEffect(float DeltaSeconds);
	void TickSteps();
	void TickSaveKeys();
	bool IsPointVisibleFrom(const FVector& Point, const FVector& Start, const FVector& Direction, float Distance, float AngleWidth, float AngleHeight, AActor* IgnoredActor) const;

public:

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void EventSlippingOnBanana();
};
