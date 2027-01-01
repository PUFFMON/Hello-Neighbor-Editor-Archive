// AAlarm: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Alarm.generated.h"

class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

// An alarm clock: switched on it ticks 15 seconds, then rings 15 seconds (the Neighbor hears it each second unless he
// set it)
UCLASS()
class HELLONEIGHBORREBORN_API AAlarm : public AFlatActor
{
	GENERATED_BODY()

public:
	AAlarm();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UAudioComponent* AudioComponent;   // 0x4D0

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FSound TickTockSound;   // 0x4D8

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FSound AlarmSound;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4F8

	// 0: off, 1: ticking, 2: ringing
	int32 m_nState;   // 0x500
	float m_fNoiseTimer;   // 0x504
	// The Neighbor switched it on
	bool m_bBySosed;   // 0x508
	float m_fTime;   // 0x50C

private:
	void OnInteractChanged(AActor* pActor);

};
