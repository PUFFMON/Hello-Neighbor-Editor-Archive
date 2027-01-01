// ALogicVolume: size 0x3C8 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "LogicVolume.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API ALogicVolume : public AVolume
{
	GENERATED_BODY()

public:
	ALogicVolume();

	// Whether a location is inside one of the initialized volumes of a type
	static bool Check(EVolumeType Type, const FVector& Location);
	// Whether a volume of the type contains the center of the actor's bounds
	static bool Check(EVolumeType Type, AActor* pActor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EVolumeType Type;   // 0x3C0

};
