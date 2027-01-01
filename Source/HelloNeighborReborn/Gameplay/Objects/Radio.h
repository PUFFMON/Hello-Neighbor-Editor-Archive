// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Radio.generated.h"

class AActor;
class UAnimationAsset;
class UAudioComponent;
class UInteractiveComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum ERadioState
{
	RADIO_ON,
	RADIO_OFF,
};

UCLASS()
class HELLONEIGHBORREBORN_API ARadio : public AFlatActor
{
	GENERATED_BODY()

public:
	ARadio();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "Radio")
	ERadioState GetRadioState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "Radio")
	void SetRadioState(ERadioState NewState);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void OnChangeRadioState(ERadioState NewState);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radio")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimOnOff;


private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	void OnInteractChange(AActor* pInteractMaker);
	ERadioState m_eState;
	float repeatSoundTimer;
	bool switchBySosed;
};
