#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehProto.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehProto : public UBehavior
{
	GENERATED_BODY()

public:
	UBehProto();

	UFUNCTION()
	void OnMatineeEnd();
};
