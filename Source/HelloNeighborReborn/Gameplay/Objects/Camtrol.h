// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camtrol")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camtrol")
	UMaterialInterface* OffMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camtrol")
	TArray<int32> OffIndexes;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(Transient)
	TArray<UMaterialInterface*> OnMaterials;

	void Prepare();
	void UpdateMonitors();
};
