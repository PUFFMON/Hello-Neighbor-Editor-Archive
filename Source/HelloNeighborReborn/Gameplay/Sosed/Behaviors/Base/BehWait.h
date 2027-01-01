// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWait.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehWait : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWait();

	void Initialize(float fDelay);

protected:
	virtual void OnTick(float DeltaTime) override;

private:
	float m_fTimer;
};
