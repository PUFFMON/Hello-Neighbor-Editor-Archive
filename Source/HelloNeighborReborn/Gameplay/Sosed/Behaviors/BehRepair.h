// UBehRepair: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRepair.generated.h"

class ATV;

// Switches the TV off: to it, and when it stands in its place and is on, the on/off animation (its notify switches
// the TV off)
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

	ATV* m_pTV;   // 0x78

};
