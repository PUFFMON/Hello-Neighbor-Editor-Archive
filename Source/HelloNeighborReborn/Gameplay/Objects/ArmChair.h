// AArmChair: size 0x570 in the original build, class flags 0x20900080, config Engine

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
	UAnimationAsset* AnimSleep;   // 0x550

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimLayDown;   // 0x558

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimWeakUp;   // 0x560


};
