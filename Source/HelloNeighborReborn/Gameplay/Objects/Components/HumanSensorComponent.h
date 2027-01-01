#pragma once

#include "HNTypes.h"
#include "HumanSensorComponent.generated.h"

class UPawnNoiseEmitterComponent;
class AActor;
class APawn;

UCLASS()
class HELLONEIGHBORREBORN_API UHumanSensorComponent : public UActorComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FHearNoiseDelegate, APawn*, Instigator, const FVector&, Location, float, Volume);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSeePawnDelegate, APawn*, Pawn);

public:
	UHumanSensorComponent(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HearingThreshold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LOSHearingThreshold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SightRadius;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SensingInterval;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HearingMaxSoundAge;

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Default")
	virtual void SetSensingInterval(const float NewSensingInterval);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Default")
	virtual void SetSensingUpdatesEnabled(const bool bEnabled);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Default")
	virtual void SetPeripheralVisionAngle(const float NewPeripheralVisionAngle);

	UFUNCTION(BlueprintPure, Category = "Default")
	float GetPeripheralVisionAngle() const;

	UFUNCTION(BlueprintPure, Category = "Default")
	float GetPeripheralVisionCosine() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	uint32 bEnableSensingUpdates : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint32 bOnlySensePlayers : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint32 bSeePawns : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint32 bHearNoises : 1;

	virtual bool IsSensorActor(const AActor* Actor) const;

	virtual bool CanSenseAnything() const;

	virtual bool ShouldCheckVisibilityOf(APawn* Pawn) const;

	virtual bool CouldSeePawn(const APawn* Other, bool bMaySkipChecks = false) const;

	virtual bool ShouldCheckAudibilityOf(APawn* Pawn) const;

	virtual bool HasLineOfSightTo(const AActor* Other) const;

	bool IsNoiseRelevant(const APawn& Pawn, const UPawnNoiseEmitterComponent& NoiseEmitterComponent, bool bSourceWithinNoiseEmitter) const;

	virtual bool CanHear(const FVector& NoiseLoc, float Loudness, bool bFailedLOS) const;

	virtual void InitializeComponent() override;

	virtual FVector GetSensorLocation() const;

	virtual FRotator GetSensorRotation() const;

protected:

	virtual void SensePawn(APawn& Pawn);

	virtual void OnTimer();

	FTimerHandle TimerHandle_OnTimer;

	virtual void SetTimer(const float TimeDelay);

	virtual void UpdateAISensing();

	AActor* GetSensorActor() const;
	AController* GetSensorController() const;

public:

	UPROPERTY(BlueprintAssignable)
	FSeePawnDelegate OnSeePawn;

	UPROPERTY(BlueprintAssignable)
	FHearNoiseDelegate OnHearNoise;

protected:

	virtual void BroadcastOnSeePawn(APawn& Pawn);

	virtual void BroadcastOnHearLocalNoise(APawn& Instigator, const FVector& Location, float Volume);

	virtual void BroadcastOnHearRemoteNoise(APawn& Instigator, const FVector& Location, float Volume);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PeripheralVisionAngle;

	UPROPERTY()
	float PeripheralVisionCosine;
};

inline float UHumanSensorComponent::GetPeripheralVisionAngle() const
{
	return PeripheralVisionAngle;
}

inline float UHumanSensorComponent::GetPeripheralVisionCosine() const
{
	return PeripheralVisionCosine;
}
