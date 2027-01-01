// UBehStun: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehStun.generated.h"

// Stunned for a time (a firework)
//
// It keeps a state of its own (m_nState hides UBehavior::m_nState, which stays 0): 0 and 2 wait for a child through
// GetChildBehavior(), which is always null (reading it fails as in the original), 1 waits for the time.
UCLASS()
class HELLONEIGHBORREBORN_API UBehStun : public UBehavior
{
	GENERATED_BODY()

public:
	UBehStun();

	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	int32 m_nState;   // 0x78
	// The time left
	float m_fTime;   // 0x7C


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehStun* FastInit(float time);   // flags 0x04020401, parms 0x10
};
