#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehHunt.generated.h"

class AControlPoint;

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

	AControlPoint* m_pTargetControlPoint;
	int32 m_nStep;
	void* m_pUnused80;
	FScanTask* m_pCurrentTask;

private:
	float m_fSearchEndTime;
	AControlPoint* GetNearestPoint();
	void Refresh();
	void ResetControlPoints();
};
