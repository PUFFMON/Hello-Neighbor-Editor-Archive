// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Alarm.generated.h"

class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

enum EAlarmState
{
	AS_Off,
	AS_Ticking,
	AS_Ringing,
};

/** Alarm clock: ticks for 15 seconds, then rings for 15 seconds. */
UCLASS()
class HELLONEIGHBORREBORN_API AAlarm : public AFlatActor
{
	GENERATED_BODY()

public:
	AAlarm();

	virtual void Tick(float DeltaSeconds) override;

	void OnInteract(AActor* User);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alarm")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alarm")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alarm")
	FSound TickTockSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alarm")
	FSound AlarmSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alarm")
	UInteractiveComponent* InteractiveComponent;

	EAlarmState State;
	/** Time until the neighbour hears the ringing again. */
	float SoundTime;
	/** The neighbour wound it up; then he does not react to it. */
	int32 bBySosed;
	float Time;
};
