// ACamtrol: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Camtrol.generated.h"

class UMaterialInterface;
class UStaticMeshComponent;

// The control panel of the cameras: while on and powered the cameras work and its OffIndexes materials are lit
UCLASS()
class HELLONEIGHBORREBORN_API ACamtrol : public AElectric
{
	GENERATED_BODY()

public:
	ACamtrol();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Remembers the lit materials of OffIndexes the first time
	void Prepare();
	// The materials and every camera's power
	void UpdateState();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* OffMaterial;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> OffIndexes;   // 0x4E8

private:
	UPROPERTY(Transient)
	TArray<UMaterialInterface*> OnMaterials;   // 0x4F8


};
