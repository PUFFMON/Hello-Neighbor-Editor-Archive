// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Volume.h"
#include "LogicVolume.generated.h"

class AActor;

UENUM(BlueprintType)
enum class EVolumeType : uint8
{
	VT_NoVisible UMETA(DisplayName = "NoVisible"),
	VT_HumanHouse UMETA(DisplayName = "HumanHouse"),
	VT_Empty UMETA(DisplayName = "Empty"),
};

UCLASS()
class HELLONEIGHBORREBORN_API ALogicVolume : public AVolume
{
	GENERATED_BODY()

public:
	ALogicVolume();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LogicVolume")
	EVolumeType Type;

	static bool Check(EVolumeType type, AActor* pActor);
	static bool Check(EVolumeType type, const FVector& location);
};
