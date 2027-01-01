// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Binoculars.generated.h"

class UInteractiveComponent;
class UStaticMeshComponent;

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API ABinoculars : public AFlatActor
{
	GENERATED_BODY()

public:
	ABinoculars();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Binoculars")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Binoculars")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Binoculars")
	float BinocularsFOV;

	int32 bZooming;
	float DefaultFOV;
	AHuman* Human;

	virtual void BeginPlay() override;

	void OnInteract(AActor* User);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);

private:
	void SetZoom(bool bZoom);

public:

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void NotZooming();

	UFUNCTION(BlueprintImplementableEvent, Category = "Hello Neighbor")
	void Zooming();
};
