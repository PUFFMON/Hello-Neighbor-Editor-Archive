#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRepair.generated.h"

class ATV;

UCLASS()
class HELLONEIGHBORREBORN_API UBehRepair : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRepair();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	ATV* m_pTV;
};
