// ABulbHolder: size 0x500 in the original build, class flags 0x20900080, config Engine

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
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BulbDeltaLocation;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator BulbDeltaRotation;   // 0x4EC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool BulbCastShadow;   // 0x4F8 mask 0xFF

};
