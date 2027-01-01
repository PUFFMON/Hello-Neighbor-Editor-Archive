// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Electric.generated.h"

class UElectricComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AElectric : public AFlatActor
{
	GENERATED_BODY()

public:
	AElectric();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Electric")
	UElectricComponent* ElectricComponent;
};
