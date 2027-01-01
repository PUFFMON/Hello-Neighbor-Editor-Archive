// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Chair.h"
#include "ArmChair.generated.h"

class UAnimationAsset;

UCLASS()
class HELLONEIGHBORREBORN_API AArmChair : public AChair
{
	GENERATED_BODY()

public:
	AArmChair() {}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimSleep;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimLayDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimWeakUp;
};
