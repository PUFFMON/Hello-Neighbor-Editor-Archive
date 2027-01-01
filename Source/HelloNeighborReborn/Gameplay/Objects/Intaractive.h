// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Intaractive.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AIntaractive : public AFlatActor
{
	GENERATED_BODY()

public:
	AIntaractive();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Intaractive", meta = (DisplayName = "StaticMeshComponent"))
	UStaticMeshComponent* StaticMeshComponent;
};
