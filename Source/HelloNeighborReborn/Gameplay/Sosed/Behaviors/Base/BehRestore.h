// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRestore.generated.h"

class AFlatActor;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehRestore : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRestore();

	UBehRestore* FastInit(AFlatActor* _pObject);

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;

private:
	AFlatActor* pObject;
};
