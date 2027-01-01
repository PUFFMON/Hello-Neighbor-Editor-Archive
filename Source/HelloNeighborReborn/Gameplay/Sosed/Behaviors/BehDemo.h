// UBehDemo: size 0xA0 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDemo.generated.h"

class AHuman;

// Plays a list of tasks one after the other (ASosed::m_DemoTasks; the scripts give their own): each task's behavior
// (TV, drink, toilet, bath, gymnastics, washing the hands, sleep, a walk to an object, a look around, a wait), the time
// of a task when it has one. When the tasks are done the Neighbor is idle. Seeing the player he attacks if m_bAttack.
UCLASS()
class HELLONEIGHBORREBORN_API UBehDemo : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDemo();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	// The tasks to play (ASosed::m_DemoTasks)
	void InitTasks(const TArray<FDemoTask>& Tasks);
	// Starts the current task's behavior (false: no task left, or a task without an object that is not a wait or a
	// look around)
	bool NextTask();

	// The task playing
	int32 m_nTask;   // 0x78
	TArray<FDemoTask> m_Tasks;   // 0x80
	// ASosed::OnSeeHuman bound to OnVisibleHuman
	FDelegateHandle m_hSeeHuman;   // 0x90
	// He attacks when he sees the player (set by the scripts that insert the demo)
	bool m_bAttack;   // 0x98

private:
	void OnVisibleHuman(AHuman* pHuman);

};
