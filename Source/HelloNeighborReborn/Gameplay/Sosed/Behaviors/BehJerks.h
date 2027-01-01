#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehJerks.generated.h"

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

	float m_fTime;
};
