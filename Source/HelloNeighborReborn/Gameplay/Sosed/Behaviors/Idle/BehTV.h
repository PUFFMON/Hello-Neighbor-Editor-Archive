// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTV.generated.h"

class ABed;
class AChair;
class AFlatActor;
class ASwitcher;
class ATV;
class ATumbler;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehTV : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTV();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

	UBehTV* FastInit(ATV* _pTV, AFlatActor* _pSitdown, float _time);

	void Initialize(ATV* pTV, float* pTimeSee);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;
	virtual void OnDestroy() override;

private:
	bool SelectPlaceSitDown();
	ATV* m_pTV;
	ABed* m_pBed;
	AChair* m_pChair;
	ATumbler* m_pTumbler;
	int32 m_nCountSeeTV;
	float m_fTimeSee;
	FRotator m_SetRotChair;
	bool m_bNeedTransformChair;

public:
	enum E_STATE
	{
		ES_COMMON,
		ES_PREPARE_TV,
		ES_PREPARE_TV2,
		ES_PREPARE_SIT,
		ES_PREPARE_SIT2,
		ES_PREPARE_SWITCHER,
		ES_PREPARE_SWITCHER2,
		ES_TO_TV,
		ES_TV_START,
		ES_TO_SIT,
		ES_SITDOWN,
		ES_WATCH,
		ES_RANDOM,
		ES_STANDUP,
		ES_TO_TV2,
		ES_END,
	};

private:
	E_STATE state;
	FVector viewLocation;
	FRotator viewRotation;
	ASwitcher* pSwitcher;
	AFlatActor* pSitObject;
	float timer;
	TArray<int32> nums;
	float timeLeft;
	bool m_bBehaviorFinish;
};
