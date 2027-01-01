// UHumanSensorComponent: size 0x118 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "HumanSensorComponent.generated.h"

class UPawnNoiseEmitterComponent;
class AActor;
class APawn;

// The engine's UPawnSensingComponent (4.12) under the game's name, the same code: every SensingInterval seconds it
// senses the player pawns (or all pawns) and broadcasts OnSeePawn / OnHearNoise. It does nothing on network clients
UCLASS()
class HELLONEIGHBORREBORN_API UHumanSensorComponent : public UActorComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FHearNoiseDelegate, APawn*, Instigator, const FVector&, Location, float, Volume);   // flags 0x00D30000, parms 0x18
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSeePawnDelegate, APawn*, Pawn);   // flags 0x00130000, parms 0x8

public:
	UHumanSensorComponent(const FObjectInitializer& ObjectInitializer);

	/** Max distance at which a makenoise(1.0) loudness sound can be heard, regardless of occlusion */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HearingThreshold;   // 0xD0

	/** Max distance at which a makenoise(1.0) loudness sound can be heard if unoccluded (LOSHearingThreshold should be > HearingThreshold) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LOSHearingThreshold;   // 0xD4

	/** Maximum sight distance. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SightRadius;   // 0xD8

	/** Amount of time between pawn sensing updates. Use SetSensingInterval() to adjust this at runtime. A value <= 0 prevents any updates. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SensingInterval;   // 0xDC

	// Max age of sounds we can hear. Should be greater than SensingInterval, or you might miss hearing some sounds!
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HearingMaxSoundAge;   // 0xE0

	/**
	 * Changes the SensingInterval.
	 * If we are currently waiting for an interval, this can either extend or shorten that interval.
	 * A value <= 0 prevents any updates.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Default")
	virtual void SetSensingInterval(const float NewSensingInterval);   // flags 0x04020404, parms 0x4

	/** Enables or disables sensing updates. The timer is reset in either case. */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Default")
	virtual void SetSensingUpdatesEnabled(const bool bEnabled);   // flags 0x04020404, parms 0x1

	/** Sets PeripheralVisionAngle. Calculates PeripheralVisionCosine from PeripheralVisionAngle */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Default")
	virtual void SetPeripheralVisionAngle(const float NewPeripheralVisionAngle);   // flags 0x04020404, parms 0x4

	UFUNCTION(BlueprintPure, Category = "Default")
	float GetPeripheralVisionAngle() const;   // flags 0x54020401, parms 0x4

	UFUNCTION(BlueprintPure, Category = "Default")
	float GetPeripheralVisionCosine() const;   // flags 0x54020401, parms 0x4

	/** If true, component will perform sensing updates. At runtime change this using SetSensingUpdatesEnabled(). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	uint32 bEnableSensingUpdates : 1;   // 0xE4 mask 0x1

	/** If true, will only sense player-controlled pawns in the world. Default: true */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint32 bOnlySensePlayers : 1;   // 0xE4 mask 0x2

	/** If true, we will perform visibility tests and will trigger notifications when a Pawn is visible. Default: true */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint32 bSeePawns : 1;   // 0xE4 mask 0x4

	/**
	 * If true, we will perform audibility tests and will be notified when a Pawn makes a noise that can be heard. Default: true
	 * IMPORTANT NOTE: If we can see pawns (bSeePawns is true), and the pawn is visible, noise notifications are not triggered.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint32 bHearNoises : 1;   // 0xE4 mask 0x8

	/** Is the given actor our owner? Used to ensure that we are not trying to sense our self / our owner. */
	virtual bool IsSensorActor(const AActor* Actor) const;

	/** Are we capable of sensing anything (and do we have any callbacks that care about sensing)? If so UpdateAISensing() will be called every sensing interval. */
	virtual bool CanSenseAnything() const;

	/** Returns true if we should check whether the given Pawn is visible (because we can see things, the Pawn is not hidden, and if the Pawn is a player and we only see players) */
	virtual bool ShouldCheckVisibilityOf(APawn* Pawn) const;

	/**
	 * Chance of seeing other pawn decreases with increasing distance or angle in peripheral vision
	 * @param bMaySkipChecks if true allows checks to be sometimes skipped if target is far away (used by periodic automatic visibility checks)
	 * @return true if the specified pawn Other is potentially visible (within peripheral vision, etc.) - still need to do LineOfSightTo() check to see if actually visible.
	 */
	virtual bool CouldSeePawn(const APawn* Other, bool bMaySkipChecks = false) const;

	/** Returns true if we should check whether we can hear the given Pawn (because we are able to hear, and the Pawn has the correct team relationship to us) */
	virtual bool ShouldCheckAudibilityOf(APawn* Pawn) const;

	/**
	 * Check line to other actor.
	 * @param Other is the actor whose visibility is being checked.
	 * @param ViewPoint is eye position visibility is being checked from.
	 * @return true if controller's pawn can see Other actor.
	 */
	virtual bool HasLineOfSightTo(const AActor* Other) const;

	/** Test whether the noise is loud enough and recent enough to care about.  bSourceWithinNoiseEmitter is true iff the
	 * noise was made by the pawn itself or within close proximity (its collision volume).  Otherwise the noise was made
	 * at significant distance from the pawn.
	 */
	bool IsNoiseRelevant(const APawn& Pawn, const UPawnNoiseEmitterComponent& NoiseEmitterComponent, bool bSourceWithinNoiseEmitter) const;

	/** @Returns true if sensor can hear this noise. Only executed if the noise has been determined to be relevant (via IsNoiseRelevant) */
	virtual bool CanHear(const FVector& NoiseLoc, float Loudness, bool bFailedLOS) const;

	//~ Begin UActorComponent Interface.
	virtual void InitializeComponent() override;
	//~ End UActorComponent Interface.

	/** Get position where hearing/seeing occurs (i.e. ear/eye position).  If we ever need different positions for hearing/seeing, we'll deal with that then! */
	virtual FVector GetSensorLocation() const;

	/**  Get the rotation of this sensor. We need this for the sight component */
	virtual FRotator GetSensorRotation() const;

protected:

	/** See if there are interesting sounds and sights that we want to detect, and respond to them if so. */
	virtual void SensePawn(APawn& Pawn);

	/** Update function called on timer intervals. */
	virtual void OnTimer();

	/** Handle for efficient management of OnTimer timer */
	FTimerHandle TimerHandle_OnTimer;   // 0xE8

	/** Modify the timer to fire in TimeDelay seconds. A value <= 0 disables the timer. */
	virtual void SetTimer(const float TimeDelay);

	/** Calls SensePawn on any Pawns that we are allowed to sense. */
	virtual void UpdateAISensing();

	AActor* GetSensorActor() const;	// Get the actor used as the actual sensor location is derived from this actor.
	AController* GetSensorController() const; // Get the controller of the sensor actor.

public:
	/** Delegate to execute when we see a Pawn. */
	UPROPERTY(BlueprintAssignable)
	FSeePawnDelegate OnSeePawn;   // 0xF0

	/** Delegate to execute when we hear a noise from a Pawn's PawnNoiseEmitterComponent. */
	UPROPERTY(BlueprintAssignable)
	FHearNoiseDelegate OnHearNoise;   // 0x100

protected:

	// Broadcasts notification that our sensor sees a Pawn, using the OnSeePawn delegates.
	virtual void BroadcastOnSeePawn(APawn& Pawn);

	// Broadcasts notification that our sensor hears a noise made local to a Pawn's position, using the OnHearNoise delegates.
	virtual void BroadcastOnHearLocalNoise(APawn& Instigator, const FVector& Location, float Volume);

	// Broadcasts notification that our sensor hears a noise made remotely from a Pawn's position, using the OnHearNoise delegates.
	virtual void BroadcastOnHearRemoteNoise(APawn& Instigator, const FVector& Location, float Volume);

	/** How far to the side AI can see, in degrees. Use SetPeripheralVisionAngle to change the value at runtime. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PeripheralVisionAngle;   // 0x110

	/** Cosine of limits of peripheral vision. Computed from PeripheralVisionAngle. */
	UPROPERTY()
	float PeripheralVisionCosine;   // 0x114
};



inline float UHumanSensorComponent::GetPeripheralVisionAngle() const
{
	return PeripheralVisionAngle;
}

inline float UHumanSensorComponent::GetPeripheralVisionCosine() const
{
	return PeripheralVisionCosine;
}
