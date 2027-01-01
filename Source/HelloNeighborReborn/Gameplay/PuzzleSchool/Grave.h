// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Grave.generated.h"

class AMechanic;
class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AGrave : public AFlatActor
{
	GENERATED_BODY()

public:
	AGrave();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	UBoxComponent* ActionBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	UStaticMeshComponent* Soil;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	AMechanic* LinkMechanic;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void SoilDown();

private:
	int32 soilNum;
};
