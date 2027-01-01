// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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
	TSubclassOf<AFlatActor> Class;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
