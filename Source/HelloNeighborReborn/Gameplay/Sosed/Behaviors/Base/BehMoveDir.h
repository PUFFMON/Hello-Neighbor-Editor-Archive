// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehMoveDir.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehMoveDir : public UBehavior
{
	GENERATED_BODY()

public:
	UBehMoveDir();

	void Initialize(const FVector& vLocation);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

private:
	float m_fNotMovingTime;
	FVector m_vPrevPos;
	FVector m_vLocation;
};
