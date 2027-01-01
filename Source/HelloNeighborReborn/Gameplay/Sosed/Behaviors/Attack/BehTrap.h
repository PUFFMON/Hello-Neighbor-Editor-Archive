#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehTrap.generated.h"

class ATrap;

UCLASS()
class HELLONEIGHBORREBORN_API UBehTrap : public UBehavior
{
	GENERATED_BODY()

public:
	UBehTrap();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	void Reload();

	ATrap* m_pTrap;
	FVector m_vLocation;
};
