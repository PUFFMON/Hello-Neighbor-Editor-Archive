// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSleep.generated.h"

class AArmChair;
class ABed;
class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UBehSleep : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSleep();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

	UBehSleep* FastInit(AFlatActor* pRestObject, float _time);

	void Initialize(AArmChair* pArmChair, float* pTimeSleep);
	void Initialize(ABed* pBed, float* pTimeSleep);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual bool OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource) override;
	virtual void OnDestroy() override;

private:
	ABed* m_pBed;
	AArmChair* m_pArmChair;
	float m_fTimeSleep;

	UBehavior* m_pBehaviorSleep;
};
