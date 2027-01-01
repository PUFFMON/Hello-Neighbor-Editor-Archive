#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAttack.generated.h"

class AHuman;
class ATrap;

UCLASS()
class HELLONEIGHBORREBORN_API UBehAttack : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAttack();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual bool InTrap(ATrap* pTrap) override;
	virtual EBehaviorMode GetSosedMode() override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	bool m_bAlwaysSee;
	FDelegateHandle m_hSeeHuman;
	FDelegateHandle m_hLostHuman;

private:
	void GoToHuman();
	void OnVisibleHuman(AHuman* pHuman);
};
