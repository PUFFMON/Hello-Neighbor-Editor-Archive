// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "BulbHolder.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABulbHolder : public AElectric
{
	GENERATED_BODY()

public:
	ABulbHolder();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BulbHolder")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BulbHolder")
	FVector BulbDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BulbHolder")
	FRotator BulbDeltaRotation;
};
