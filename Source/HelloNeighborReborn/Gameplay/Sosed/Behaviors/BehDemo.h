#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDemo.generated.h"

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API UBehDemo : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDemo();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	void InitTasks(const TArray<FDemoTask>& Tasks);
	bool NextTask();

	int32 m_nTask;
	TArray<FDemoTask> m_Tasks;
	FDelegateHandle m_hSeeHuman;
	bool m_bAttack;

private:
	void OnVisibleHuman(AHuman* pHuman);
};
