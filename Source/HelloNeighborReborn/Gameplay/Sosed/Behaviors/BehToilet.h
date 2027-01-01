// UBehToilet: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehToilet.generated.h"

class AToilet;

// Uses the toilet for 10 seconds (the toilet sound), then washes his hands at a wash stand within 1000 when there is
// one
UCLASS()
class HELLONEIGHBORREBORN_API UBehToilet : public UBehavior
{
	GENERATED_BODY()

public:
	UBehToilet();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	AToilet* m_pToilet;   // 0x78
	// The time left
	float m_fTime;   // 0x80

};
