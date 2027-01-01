// UBehCheckCupboard: size 0x78 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheckCupboard.generated.h"

class ACupboard;

// Checks a cupboard: walks to it, opens it; the player in it: the afraid animation, the choke, the player caught; else
// closes it again.
//
// States: 4 walking to it, 18 opening, 33 afraid, 2 the choke, 19 closing
UCLASS()
class HELLONEIGHBORREBORN_API UBehCheckCupboard : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheckCupboard();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	ACupboard* m_pCupboard;   // 0x70
};
