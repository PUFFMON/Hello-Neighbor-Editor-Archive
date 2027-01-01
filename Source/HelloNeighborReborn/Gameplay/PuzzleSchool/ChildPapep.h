// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "ChildPapep.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AChildPapep : public AFlatActor
{
	GENERATED_BODY()

public:
	AChildPapep();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ChildPapep")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ChildPapep")
	bool bAircraft;
};
