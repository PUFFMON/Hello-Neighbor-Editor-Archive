// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Dummy.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADummy : public AFlatActor
{
	GENERATED_BODY()

public:
	ADummy();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dummy")
	UStaticMeshComponent* StaticMeshComponent;
};
