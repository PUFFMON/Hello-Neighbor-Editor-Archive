// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehJerks.generated.h"

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehJerks : public UBehavior
{
	GENERATED_BODY()

public:
	UBehJerks();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(float fTime);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual void OnDestroy() override;

private:
	float m_fTime;
};
