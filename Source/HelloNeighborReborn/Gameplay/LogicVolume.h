#pragma once

#include "HNTypes.h"
#include "LogicVolume.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API ALogicVolume : public AVolume
{
	GENERATED_BODY()

public:
	ALogicVolume();

	static bool Check(EVolumeType Type, const FVector& Location);
	static bool Check(EVolumeType Type, AActor* pActor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EVolumeType Type;
};
