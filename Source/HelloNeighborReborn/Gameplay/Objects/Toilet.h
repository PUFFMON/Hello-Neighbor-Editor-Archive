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
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimToiletStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimToiletLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimToiletEnd;
};
