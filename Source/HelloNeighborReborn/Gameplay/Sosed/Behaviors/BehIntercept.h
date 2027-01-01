#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehIntercept.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UBehIntercept : public UBehavior
{
	GENERATED_BODY()

public:
	UBehIntercept();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

private:
	FVector m_vProgressLocation;
	float m_fProgressTime;
};
