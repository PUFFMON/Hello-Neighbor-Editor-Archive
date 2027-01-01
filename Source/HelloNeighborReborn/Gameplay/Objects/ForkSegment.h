// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "ForkSegment.generated.h"

class UPhysicsConstraintComponent;
class USphereComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AForkSegment : public AActor
{
	GENERATED_BODY()

public:
	AForkSegment();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ForkSegment")
	UPhysicsConstraintComponent* ConstraintComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ForkSegment")
	USphereComponent* SphereComponent;
};
