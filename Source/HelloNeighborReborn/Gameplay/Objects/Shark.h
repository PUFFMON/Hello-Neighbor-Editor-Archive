// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Shark.generated.h"

class AHuman;
class AWater;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AShark : public AFlatActor
{
	GENERATED_BODY()

public:
	AShark();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shark")
	UStaticMeshComponent* StaticMeshComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	AWater* pWater;
	AHuman* pHuman;
	FVector targetPoint;
	float timer;
	void MoveToPoint(const FVector& point);
	FVector GetRandPoint();
	AWater* FindWater();
};
