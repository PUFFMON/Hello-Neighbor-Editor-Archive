#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Camtrol.generated.h"

class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACamtrol : public AElectric
{
	GENERATED_BODY()

public:
	ACamtrol();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void Prepare();
	void UpdateState();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* OffMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> OffIndexes;

private:
	UPROPERTY(Transient)
	TArray<UMaterialInterface*> OnMaterials;
};
