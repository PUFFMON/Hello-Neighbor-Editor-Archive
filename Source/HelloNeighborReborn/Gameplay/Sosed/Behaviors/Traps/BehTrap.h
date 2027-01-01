// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTrap.generated.h"

class ATrap;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehTrap : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTrap();

	void Init(const FVector& vSetPointTrap);
	void Init(ATrap* pTrap);
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

private:
	void ReloadTrap();
	bool FindPointToSetTrap(FVector& vPointPos);
	ATrap* m_pTrap;
	FVector m_vPosInstallTrap;
	FVector m_vSetPoint;
	float m_fTimer;
};
