// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Simple.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASimple : public AFlatActor
{
	GENERATED_BODY()

public:
	ASimple();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Simple")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Simple")
	TSubclassOf<class AFlatActor> Class;
};
