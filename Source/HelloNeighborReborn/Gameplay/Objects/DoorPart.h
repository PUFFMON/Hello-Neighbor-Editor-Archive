// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "DoorPart.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADoorPart : public AFlatActor
{
	GENERATED_BODY()

public:
	ADoorPart();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DoorPart")
	UStaticMeshComponent* StaticMeshComponent;
};
