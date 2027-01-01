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

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BulbDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator BulbDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool BulbCastShadow;
};
