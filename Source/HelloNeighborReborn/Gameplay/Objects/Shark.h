// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Shark.generated.h"

class AWater;
class AHuman;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AShark : public AFlatActor
{
	GENERATED_BODY()

public:
	AShark();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** The water it is in, or nullptr. Ice does not count. */
	AWater* FindWater() const;

	FVector GetRandomTarget() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shark")
	UStaticMeshComponent* StaticMeshComponent;

	AWater* Water;
	AHuman* Human;
	/** Where it swims to. */
	FVector Target;
	/** Time until it picks a new place. */
	float TargetTime;
};
