// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Crow.generated.h"

class AHuman;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACrow : public AFlatActor
{
	GENERATED_BODY()

public:
	ACrow();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crow")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crow")
	FSound SeeSound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	AHuman* pHuman;
	float timer;
};
