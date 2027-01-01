// AToilet: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Toilet.generated.h"

class UAnimationAsset;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AToilet : public AFlatActor
{
	GENERATED_BODY()

public:
	AToilet();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimToiletStart;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimToiletLoop;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimToiletEnd;   // 0x4E0


};
