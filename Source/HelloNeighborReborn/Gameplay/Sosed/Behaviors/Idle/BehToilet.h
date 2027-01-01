// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehToilet.generated.h"

class AToilet;

UCLASS()
class HELLONEIGHBORREBORN_API UBehToilet : public UBehavior
{
	GENERATED_BODY()

public:
	UBehToilet();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(AToilet* pToilet, float* pTime);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual void OnDestroy() override;

private:
	AToilet* m_pToilet;
	float m_fTime;
};
