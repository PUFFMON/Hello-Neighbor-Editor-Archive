// UBehTrap: size 0x90 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTrap.generated.h"

class ATrap;

// Sets a trap: with none given, to a place (100 short of it, a step back there), the trap spawned by his blueprint
// (ASosed::SetTrap) and turned away from him; a given trap that went off is charged again. Either way the trap is
// opened at the end of the reload animation (Reload).
UCLASS()
class HELLONEIGHBORREBORN_API UBehTrap : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTrap();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	// The end of the reload animation, the trap opened (ATrap::CheckEnable)
	void Reload();

	ATrap* m_pTrap;   // 0x78
	// Where a new trap goes
	FVector m_vLocation;   // 0x80

};
