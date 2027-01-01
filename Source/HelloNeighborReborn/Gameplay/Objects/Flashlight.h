#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Flashlight.generated.h"

class UInteractiveComponent;
class USpotLightComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFlashlight : public AFlatActor
{
	GENERATED_BODY()

public:
	AFlashlight();

	bool IsOn() const;
	UInteractiveComponent* GetInteractiveComponent() const { return InteractiveComponent; }
	FVector GetBeamLocation() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpotLightComponent* SpotLightComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound SwitchOnSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound SwitchOffSound;

private:
	void OnInteractChanged(AActor* pActor);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);
	void UpdateLights(EFlatMode Mode);
};
