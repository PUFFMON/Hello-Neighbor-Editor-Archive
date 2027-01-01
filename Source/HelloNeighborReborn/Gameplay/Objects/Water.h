// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Objects/Electric.h"
#include "Water.generated.h"

class AActor;
class AFlatActor;
class APhysicsVolume;
class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AWater : public AElectric
{
	GENERATED_BODY()

public:
	AWater();

	UPROPERTY(BlueprintReadOnly, Category = "Water")
	UStaticMeshComponent* CubeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	UMaterialInterface* IceMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	UMaterialInterface* WaterMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	EWaterMode Mode;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void NotifyActorBeginOverlap(AActor* pActor) override;
	virtual void NotifyActorEndOverlap(AActor* pActor) override;
	void SetMode(EWaterMode mode);
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	TArray<AFlatActor*> swimmings;
	APhysicsVolume* pPhysicsVolume;
	bool firstCheck;
	void ElectricityOn();
	void ElectricityOff();
	void Refresh();
};
