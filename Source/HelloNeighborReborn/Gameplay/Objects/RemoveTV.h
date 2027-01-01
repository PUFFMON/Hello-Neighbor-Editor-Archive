// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "RemoveTV.generated.h"

class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARemoveTV : public AFlatActor
{
	GENERATED_BODY()

public:
	ARemoveTV();

	void OnInteract(AActor* User);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RemoveTV")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RemoveTV")
	UInteractiveComponent* InteractiveComponent;
};
