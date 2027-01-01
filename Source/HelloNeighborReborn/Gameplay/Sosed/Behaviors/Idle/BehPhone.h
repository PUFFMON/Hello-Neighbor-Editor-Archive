// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehPhone.generated.h"

class AHandset;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehPhone : public UBehavior
{
	GENERATED_BODY()

public:
	UBehPhone();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehPhone* FastInit(AHandset* pHandset);


protected:
	virtual void OnStart() override;

private:
	AHandset* pHandset;
};
