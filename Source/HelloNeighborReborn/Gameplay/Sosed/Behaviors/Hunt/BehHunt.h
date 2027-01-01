// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehHunt.generated.h"

class AActor;
class AControlPoint;
class AFlatActor;
struct UNeighborTask;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehHunt : public UBehavior
{
	GENERATED_BODY()

public:
	UBehHunt();

	enum ESubState
	{
		SS_NONE,
		SS_MOVE,
		SS_LOOKAROUND,
	};
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;
	virtual void OnDestroy() override;
	virtual bool OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource) override;
	virtual bool OnLook(AFlatActor* pObject) override;
	virtual bool OnAddNewTask(bool bNeedRunTask) override;

private:
	void SetSubState(ESubState eSubState);
	AControlPoint* GetNearControlPoint() const;
	bool MoveToControlPoint();
	void ResetControlPoint();
	void Refresh();
	AControlPoint* m_pTargetControlPoint;
	ESubState m_eSubState;
	AActor* m_pCheckActor;
	const UNeighborTask* m_pCurrentTask;
	float m_fTimer;
};
