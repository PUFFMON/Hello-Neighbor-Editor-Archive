#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Water.generated.h"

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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

	void SetMode(EWaterMode NewMode);

	UPROPERTY(BlueprintReadOnly)
	UStaticMeshComponent* CubeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* IceMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* WaterMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EWaterMode Mode;

	TArray<AFlatActor*> m_Objects;
	APhysicsVolume* pPhysicsVolume;
	bool m_bTicked;

private:
	void Refresh();
};
