#pragma once

#include "Gameplay/Objects/Chair.h"
#include "ArmChair.generated.h"

class UAnimationAsset;

UCLASS()
class HELLONEIGHBORREBORN_API AArmChair : public AChair
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSleep;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimLayDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWeakUp;
};
