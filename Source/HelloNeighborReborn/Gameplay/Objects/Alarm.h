#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Alarm.generated.h"

class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AAlarm : public AFlatActor
{
	GENERATED_BODY()

public:
	AAlarm();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FSound TickTockSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FSound AlarmSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	int32 m_nState;
	float m_fNoiseTimer;
	bool m_bBySosed;
	float m_fTime;

private:
	void OnInteractChanged(AActor* pActor);
};
