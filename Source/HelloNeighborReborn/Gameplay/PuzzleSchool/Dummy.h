// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
