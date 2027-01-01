// UBehHunt: size 0x90 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehHunt.generated.h"

class AControlPoint;

// Searches the house (BEH_HUNT). The Neighbor's scan tasks come first (ASosed::m_ScanTasks; OnListen, OnLook: the
// current one replaced). No task: the nearest control point not checked yet (to it, a look around), preferring the ones
// within 200 in height of where the player was seen last; all checked: from the start again.
UCLASS()
class HELLONEIGHBORREBORN_API UBehHunt : public UBehavior
{
	GENERATED_BODY()

public:
	UBehHunt();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor) override;
	virtual bool OnLook(AFlatActor* pActor) override;
	virtual bool OnScanChanged(bool bInterrupt) override;

	AControlPoint* m_pTargetControlPoint;   // 0x70
	// The step at the control point (1 walking to it, 2 looking around)
	int32 m_nStep;   // 0x78
	// Never used
	void* m_pUnused80;   // 0x80
	// The task being done (in the Neighbor's scan tasks)
	FScanTask* m_pCurrentTask;   // 0x88

private:
	// The nearest control point not checked yet (within 200 in height of where the player was seen last if there is
	// one)
	AControlPoint* GetNearestPoint();
	// The next thing to do: a task, a control point; all checked: the control points from the start again
	void Refresh();
	// No control point checked
	void ResetControlPoints();
};
