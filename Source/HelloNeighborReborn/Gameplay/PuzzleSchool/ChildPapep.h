// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
