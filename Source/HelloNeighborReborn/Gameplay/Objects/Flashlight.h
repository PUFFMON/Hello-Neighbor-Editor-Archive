// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Flashlight.generated.h"

class UInteractiveComponent;
class USpotLightComponent;
class UStaticMeshComponent;

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API AFlashlight : public AFlatActor
{
	GENERATED_BODY()

public:
	AFlashlight();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	USpotLightComponent* SpotlightComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	UInteractiveComponent* InteractiveComponent;

	AHuman* Human;

	virtual void BeginPlay() override;

	void OnInteract(AActor* User);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);
};
