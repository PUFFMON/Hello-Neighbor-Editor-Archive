// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDemo.generated.h"

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API UBehDemo : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDemo();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(const TArray<FDemoTask>& Tasks);
	void NeedAttack(bool bAttack);

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	bool NextTask();
	void OnVisibleHuman(AHuman* pHuman);
	int32 m_nCurTask;
	TArray<FDemoTask> m_Tasks;
	FDelegateHandle m_HandleDelegate;
	bool m_bNeedAttack;
};
