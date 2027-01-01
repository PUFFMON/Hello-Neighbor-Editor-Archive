#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehHouseWork.generated.h"

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API UBehHouseWork : public UBehavior
{
	GENERATED_BODY()

public:
	UBehHouseWork();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual EBehaviorMode GetSosedMode() override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor) override;
	virtual bool OnCrash(AFlatActor* pActor) override;
	virtual bool OnLook(AFlatActor* pActor) override;
	virtual bool OnEffect(ESosedEffect eEffect, AActor* pActor) override;
	virtual bool OnScanChanged(bool bInterrupt) override;

	bool CheckDanger();
	int32 SelectTask();
	void TryRestore();

	int32 m_nState;
	int32 m_nTask;
	AFlatActor* m_pObject;
	TArray<AFlatActor*> m_HeardObjects;
	TArray<AFlatActor*> m_MovedObjects;
	int32 m_nTrap;
	FDelegateHandle m_hSeeHuman;
	FScanTask* m_pCurrentTask;

private:
	TArray<int32> m_TaskOrder;
	TMap<TWeakObjectPtr<AFlatActor>, float> m_FailedObjects;
	TWeakObjectPtr<AFlatActor> m_ActiveObject;
	AFlatActor* FindTaskObject(UClass* Class);
	void OnVisibleHuman(AHuman* pHuman);

	UFUNCTION()
	void OnMatineeEnd();
};
