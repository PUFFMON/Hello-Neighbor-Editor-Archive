// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRadio.generated.h"

class AChair;
class ARadio;

UCLASS()
class HELLONEIGHBORREBORN_API UBehRadio : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRadio();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Init(ARadio* pRadio);

protected:
	virtual void OnTick(float DeltaTime) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	bool SelectRandomPlace();

public:
	enum E_STATE
	{
		ES_PREPARE_CHAIR,
		ES_TO_RADIO,
		ES_SIT,
		ES_PAUSE,
		ES_TO_RADIO2,
	};

private:
	E_STATE state;
	ARadio* m_pRadio;
	AChair* pChair;
	float timeLeft;
};
