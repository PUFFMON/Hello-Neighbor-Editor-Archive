// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Generator.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AGenerator : public AElectric
{
	GENERATED_BODY()

public:
	AGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator")
	UStaticMeshComponent* StaticMeshComponent;
};
