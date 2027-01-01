// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Alarm.generated.h"

class AActor;
class UAudioComponent;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AAlarm : public AFlatActor
{
	GENERATED_BODY()

public:
	AAlarm();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Alarm")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alarm")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alarm")
	FSound TickTockSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alarm")
	FSound AlarmSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UInteractiveComponent* InteractiveComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	enum E_STATE
	{
		ES_NONE,
		ES_WAIT,
		ES_ALARM,
	};

private:
	E_STATE state;
	float repeatSoundTimer;
	bool switchBySosed;
	float timer;
	void OnInteractChange(AActor* pInteractMaker);
};
