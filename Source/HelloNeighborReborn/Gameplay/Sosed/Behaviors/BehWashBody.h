// UBehWashBody: size 0x90 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWashBody.generated.h"

class ABath;

// Takes a bath: opens the tap, gets in, washes for 20 seconds, gets out, closes the tap (the bath's blueprint gets
// the notifies of the tap animations)
//
// It keeps a state of its own (m_nState hides UBehavior::m_nState, which stays 0): 0 walking to the bath, 1 the tap
// opened, 3 in the bath, 4 out, 5 the tap closed.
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

	int32 m_nState;   // 0x78
	ABath* m_pBath;   // 0x80
	// The washing time left
	float m_fTime;   // 0x88

};
