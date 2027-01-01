// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Containers/List.h"
#include "Framework/Types.h"
#include "GameFramework/Character.h"
#include "Sosed.generated.h"

class ADoor;
class AFlatActor;
class AHuman;
class AMantrap;
class FSosedTask;
class UAnimInstance;
class UAnimationAsset;
class USoundCue;

USTRUCT(BlueprintType)
struct FSosedAnimations
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	TSubclassOf<UAnimInstance> BaseBlueprintClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* OpenDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* JumpStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* JumpLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* JumpEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Choke;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Training1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Training2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* TVStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* TVSit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* TVRandom1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* TVRandom2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* TVRandom3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Sitdown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Standup;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BedStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BedEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* PourFlowers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* FloorAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* FloorMove;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* FloorStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BathWash;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BathIn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BathOut;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BathOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* WashHands;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Mantrap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* OpenDoubleDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BedLookStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BedLookTake;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* BedLook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* KnockDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* SlipAndFall;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* Slipping;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* LookAround;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SosedAnimations")
	UAnimationAsset* CountTime;

	FSosedAnimations()
	{
		OpenDoor = nullptr;
		JumpStart = nullptr;
		JumpLoop = nullptr;
		JumpEnd = nullptr;
		Choke = nullptr;
		Training1 = nullptr;
		Training2 = nullptr;
		TVStart = nullptr;
		TVSit = nullptr;
		TVRandom1 = nullptr;
		TVRandom2 = nullptr;
		TVRandom3 = nullptr;
		Sitdown = nullptr;
		Standup = nullptr;
		BedStart = nullptr;
		BedEnd = nullptr;
		PourFlowers = nullptr;
		FloorAction = nullptr;
		FloorMove = nullptr;
		FloorStart = nullptr;
		BathWash = nullptr;
		BathIn = nullptr;
		BathOut = nullptr;
		BathOpen = nullptr;
		WashHands = nullptr;
		Mantrap = nullptr;
		OpenDoubleDoor = nullptr;
		BedLookStart = nullptr;
		BedLookTake = nullptr;
		BedLook = nullptr;
		KnockDoor = nullptr;
		SlipAndFall = nullptr;
		Slipping = nullptr;
		LookAround = nullptr;
		CountTime = nullptr;
	}
};

USTRUCT(BlueprintType)
struct FHeadData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeadData")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeadData")
	FRotator DeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeadData")
	float Distance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeadData")
	float AngleWidth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HeadData")
	float AngleHeight;

	FHeadData()
	{
		DeltaLocation = FVector::ZeroVector;
		DeltaRotation = FRotator::ZeroRotator;
		Distance = 0.0f;
		AngleWidth = 0.0f;
		AngleHeight = 0.0f;
	}
};

enum ESosedSight
{
	SS_NotSeen,

	/** Sees only a part of the player and needs a second to be sure. */
	SS_Noticing,
	SS_Seen,
};

/** A sound he heard or an item he saw. He does not react to the same one again for a minute. */
struct FSosedMemory
{
	/** Not set for a sound. Only compared. */
	const AFlatActor* Item;
	FSound Sound;
	FVector Location;
	float Time;
};

/** An item he used or pushed in the last five seconds. */
struct FTouchedItem
{
	TWeakObjectPtr<AFlatActor> Item;
	float Time;
};

/** A door he opened. He closes it when he is a metre away. */
struct FDoorToClose
{
	ADoor* Door;
	bool bMovingAway;
	float Distance;

	/** Always 0, use unknown. */
	int64 Unknown_10;
};

/** The neighbour. "Sosed" is Russian for neighbour. */
UCLASS()
class HELLONEIGHBORREBORN_API ASosed : public ACharacter
{
	GENERATED_BODY()

public:
	ASosed();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	/** The neighbour of the running level, or nullptr. */
	static ASosed* Get();

	// What the player and the items tell the neighbour. His running task reacts to it.
	void HearSound(const FSound& Sound, const FVector& Location, AActor* Source);
	void SeeItem(AFlatActor* Item);
	bool CanSee(AFlatActor* Item) const;

	/** True while he attacks (task type 3); doors, windows and the door bell ask for this. */
	bool IsHunting() const;

	/** Stepped into a bear trap of the player. */
	void StepInTrap(AMantrap* Mantrap);

	/** Slips on a banana peel. */
	void SlipOnBanana(float Duration, AActor* Banana);

	/** Back to a random start point with nothing in his hands. Bound to AHelloNeighborRebornGameMode::OnResetRound. */
	void ResetRound();

	// ---- For his tasks
	FVector GetEyeLocation() const;
	FRotator GetHeadRotation() const;

	/** How much of the player he sees, 0 to 0.96. bAllAround: also behind him. */
	float GetHumanVisibility(bool bAllAround) const;
	void SetYaw(float Yaw);

	/** Back to the animation blueprint. */
	void ResetAnimation();

	/** Turns his head until PopHead. */
	void PushHeadYaw(float Yaw);
	void PopHead();

	void TakeInFirstHand(AFlatActor* Item);
	void TakeInSecondHand(AFlatActor* Item);

	/** Drops the item if it is this one; nullptr = whatever it is. */
	bool DropFirstHand(AFlatActor* Item = nullptr);
	bool DropSecondHand(AFlatActor* Item = nullptr);
	bool IsHolding(const AFlatActor* Item) const;

	void AddTouched(AFlatActor* Item);
	bool WasTouched(const AFlatActor* Item) const;

	void RememberSound(const FSound& Sound, const FVector& Location);
	void RememberItem(const AFlatActor* Item);
	bool KnowsSound(const FSound& Sound) const;

	/** Did he see the item here already? */
	bool KnowsItem(const AFlatActor* Item) const;
	void AddDoorToClose(ADoor* Door);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FSosedAnimations Animations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	FHeadData Head;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sosed")
	USoundCue* StepSound;

	/** The player of this level. */
	AHuman* Human;
	ESosedSight Sight;
	float NoticeTime;

	/** Where he looks instead of straight ahead; the last one counts. */
	TArray<FRotator> HeadOverride;

	/** Native members that no decoded function uses (offset 0x690). */
	uint8 Unknown_690[40];

	TWeakObjectPtr<AFlatActor> FirstHand;
	TWeakObjectPtr<AFlatActor> SecondHand;

	/** Grows with every changed item he finds. At 1 he starts to hunt. */
	float Suspicion;

	/** Time since the last step sound. */
	float StepTime;
	TDoubleLinkedList<FSosedMemory> Memories;
	TDoubleLinkedList<FTouchedItem> TouchedItems;
	TArray<FDoorToClose> DoorsToClose;

	/** How often he got stuck lately. Nothing reads it but the debug text of the original. */
	int32 StuckCount;
	float StuckTime;

	/** Everything he does, see FSosedTask. */
	FSosedTask* RootTask;

private:
	void MoveToStart();
	void UpdateSight(float DeltaSeconds);

public:

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	FVector GetSpeed();

	UFUNCTION(BlueprintCallable, Category = "Hello Neighbor")
	void OnAnimationStep();
};
