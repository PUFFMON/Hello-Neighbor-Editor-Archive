// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "FlatActor.generated.h"

class ASosed;
class UApplyComponent;
class UFlatComponent;
class UHelperComponent;
class UInteractiveComponent;
class UWaterComponent;

/** Base class of everything that can be picked up, used, thrown or switched. */
UCLASS()
class HELLONEIGHBORREBORN_API AFlatActor : public AActor
{
	GENERATED_BODY()

public:
	AFlatActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatActor")
	UFlatComponent* FlatComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatActor")
	UWaterComponent* WaterComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlatActor")
	UHelperComponent* HelperComponent;

	/** Counts down to the next check whether the neighbour sees the item. */
	float SosedCheckTime;

	/** The neighbour of this level. */
	ASosed* Sosed;
	bool bSeenBySosed;

	/** Time since the item last made a sound by hitting something. */
	float CollideSoundTime;

	// The two remembered states, see UHelperComponent
	USceneComponent* SavedAttachParent[2];
	EFlatMode SavedMode[2];
	FVector SavedLocation[2];
	FRotator SavedRotation[2];
	FVector SavedRelativeLocation[2];
	FRotator SavedRelativeRotation[2];

	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Wakes everything that lies on the item and destroys it. */
	virtual void Remove();

	/** Can the player pick it up? Only AWall says no. */
	virtual bool CanTake() const;

	UPrimitiveComponent* GetRootPrimitive() const;
	UApplyComponent* GetApplyComponent() const;
	UInteractiveComponent* GetInteractiveComponent() const;

	/** Plays a sound in the middle of an actor and lets the neighbour hear it. */
	static void PlayItemSound(AActor* Source, const FSound& Sound, bool bPlay, bool bNotifySosed);

	/** Moves the item to a spot that is given relative to another actor. With bTurnOffset the offset itself is also turned by DeltaRotation. */
	void PlaceOn(const AActor* Base, const FVector& DeltaLocation, const FRotator& DeltaRotation, bool bTurnOffset);

	/** Save files remember other items by their name. */
	static void SaveActorName(FArchive& Ar, const AActor* Actor);
	static AFlatActor* LoadActorByName(FArchive& Ar);

	/** Bound to AHelloNeighborRebornGameMode::OnResetRound. */
	void ResetRound();

	void SaveFlatState(int32 Slot);
	void LoadFlatState(int32 Slot, bool bReset);
	void CompareFlatState(int32 Slot, bool& bSame);
	void SaveFlatGame(FArchive& Ar);
	void LoadFlatGame(FArchive& Ar);

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void EventRefreshGameData();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void OnActionApply(AActor* HitActor);

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void OnActionComponent();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void OnTakeLeftHandle();

private:
	UFUNCTION()
	void OnHit(AActor* pSelfActor, AActor* pOtherActor, FVector normalImpulse, const FHitResult& hit);
};
