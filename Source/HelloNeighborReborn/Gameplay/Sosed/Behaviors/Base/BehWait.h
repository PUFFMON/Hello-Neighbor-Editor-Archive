// UBehWait: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehWait.generated.h"

// Waits for a time
UCLASS()
class HELLONEIGHBORREBORN_API UBehWait : public UBehavior
{
	GENERATED_BODY()

public:
	UBehWait();

	virtual void OnTick(float DeltaTime) override;

	// The time left
	float m_fTime;   // 0x78

};
