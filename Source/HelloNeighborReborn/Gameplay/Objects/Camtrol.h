// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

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

	/** Remembers the materials the monitor was placed with. */
	void SaveMaterials();
	void OnElectric();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camtrol")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camtrol")
	UMaterialInterface* OffMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camtrol")
	TArray<int32> OffIndexes;

	UPROPERTY(Transient)
	TArray<UMaterialInterface*> OnMaterials;
};
