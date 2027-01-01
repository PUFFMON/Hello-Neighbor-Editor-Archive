// UBehIntercept: size 0x78 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehIntercept.generated.h"

// Runs straight at the player while nothing is in the way (ASosed::IsTargetReachable)
UCLASS()
class HELLONEIGHBORREBORN_API UBehIntercept : public UBehavior
{
	GENERATED_BODY()

public:
	UBehIntercept();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

};
