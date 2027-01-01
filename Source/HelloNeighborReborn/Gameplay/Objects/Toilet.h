// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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
	virtual bool IsSave() const { return false; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Toilet")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimToiletStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimToiletLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimToiletEnd;
};
