// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAttack.generated.h"

class AFlatActor;
class AHuman;
class ATrap;

UCLASS()
class HELLONEIGHBORREBORN_API UBehAttack : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAttack();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

	UBehAttack* FastInit(bool _alwaysVisibling);

	virtual bool InTrap(ATrap* pTrap) override;

protected:
	virtual void OnTick(float DeltaTime) override;
	virtual void OnStart() override;
	virtual EBehaviorMode GetSelfMode() override;
	virtual bool OnCollide(AFlatActor* pObject) override;
	virtual bool OnHide(AFlatActor* pObject) override;
	virtual void OnDestroy() override;

private:
	void OnVisibleHuman(AHuman* pHuman);
	void OnLoseHuman();
	void Hunting();
	bool alwaysVisibling;
	FDelegateHandle DelegateHandleVisible;
	FDelegateHandle DelegateHandleLose;
};
