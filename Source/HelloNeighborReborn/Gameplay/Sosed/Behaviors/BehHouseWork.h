// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehHouseWork.generated.h"

class AFlatActor;
class AHuman;
struct UNeighborTask;

UCLASS()
class HELLONEIGHBORREBORN_API UBehHouseWork : public UBehavior
{
	GENERATED_BODY()

public:
	UBehHouseWork();

	enum EAction
	{
		EA_UNKNOWN,
		EA_TV,
		EA_DRINK,
		EA_TOILET,
		EA_BATH,
		EA_GYMNASTICS,
		EA_WASHHANDS,
		EA_SLEEP,
		EA_RADIO,
		EA_ANIMPOINT,
		EA_MAX,
	};
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual void OnDestroy() override;
	virtual bool OnEffect(ESosedEffect effect, AFlatActor* pSource) override;
	virtual bool OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource) override;
	virtual bool OnLook(AFlatActor* pObject) override;
	virtual bool OnCollide(AFlatActor* pObject) override;
	virtual bool OnAddNewTask(bool bNeedRunTask) override;
	virtual EBehaviorMode GetSelfMode() override;

private:
	bool CheckHumanVisible();
	void TryAction();
	EAction SelectRandomObject();
	void OnVisibleHuman(AHuman* pHuman);

public:
	enum E_STATE
	{
		ES_ACTION,
		ES_CONCENTRATE,
		ES_CHECK,
		ES_RESTORE,
		ES_TRAP,
		ES_EFFECT,
		ES_DEAD_MATINEE,
		BS_EXECUTE_TASK,
	};

private:
	E_STATE state;
	EAction action;
	AFlatActor* pCurRestore;
	TArray<AFlatActor*> curStimulus;
	TArray<AFlatActor*> curRestores;
	int32 totalId;
	E_STATE prevState;
	FDelegateHandle DelegateHandle;
	const UNeighborTask* m_pCurrentTask;

	UFUNCTION()
	void OnMatineeEnd();
};
