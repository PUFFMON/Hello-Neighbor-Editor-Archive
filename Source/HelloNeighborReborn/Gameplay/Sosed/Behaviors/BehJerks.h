// UBehJerks: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehJerks.generated.h"

// Does his exercises for 20 seconds at a free place 50 to 1000 away (tried every 15 "degrees" around him, which the
// original passes to sin/cos as radians): the training animations at random
UCLASS()
class HELLONEIGHBORREBORN_API UBehJerks : public UBehavior
{
	GENERATED_BODY()

public:
	UBehJerks();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	// The exercise time left
	float m_fTime;   // 0x78

};
