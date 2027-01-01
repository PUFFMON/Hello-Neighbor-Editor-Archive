// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWashBody.generated.h"

class ABath;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehWashBody : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWashBody();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ABath* pBath, float* pTime);

protected:
	virtual void OnStart() override;
	virtual void OnTick(float deltaTime) override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;

public:
	enum E_STATE
	{
		ES_TO_BATH,
		ES_OPEN,
		ES_ENTER,
		ES_WASH,
		ES_EXIT,
		ES_CLOSE,
	};

private:
	E_STATE state;
	ABath* m_pBath;
	float m_fTime;
};
