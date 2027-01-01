// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Water.generated.h"

class UMaterialInterface;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EWaterMode : uint8
{
	WM_Liquid,
	WM_Ice,
	WM_Disabled,
};

UCLASS()
class HELLONEIGHBORREBORN_API AWater : public AElectric
{
	GENERATED_BODY()

public:
	AWater();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

	void SetMode(EWaterMode NewMode);

	/** With power it is water, without it freezes. */
	void OnSetOn();
	void OnSetOff();

	UPROPERTY(BlueprintReadOnly, Category = "Water")
	UStaticMeshComponent* CubeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	UMaterialInterface* IceMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	UMaterialInterface* WaterMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	EWaterMode Mode;

	/** The items in the water. */
	TArray<AFlatActor*> Items;
	/** The swimming volume at the same place. */
	APhysicsVolume* PhysicsVolume;
	/** The items that were in the water from the start were looked up. */
	int32 bItemsFound;
};
