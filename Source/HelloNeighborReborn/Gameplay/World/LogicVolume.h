// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Volume.h"
#include "LogicVolume.generated.h"

UENUM(BlueprintType)
enum class EVolumeType : uint8
{
	VT_Traps,
	VT_NoVisible,
};

UCLASS()
class HELLONEIGHBORREBORN_API ALogicVolume : public AVolume
{
	GENERATED_BODY()

public:
	ALogicVolume();

	/** True if the point is inside the box of any volume of this type. */
	static bool IsInside(EVolumeType VolumeType, const FVector& Location);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LogicVolume")
	EVolumeType Type;
};
