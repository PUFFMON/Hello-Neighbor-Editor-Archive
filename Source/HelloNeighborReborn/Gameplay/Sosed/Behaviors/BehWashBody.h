#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWashBody.generated.h"

class ABath;

UCLASS()
class HELLONEIGHBORREBORN_API UBehWashBody : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWashBody();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	int32 m_nState;
	ABath* m_pBath;
	float m_fTime;
};
