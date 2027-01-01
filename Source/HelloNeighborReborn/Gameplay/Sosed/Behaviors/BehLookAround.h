#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehLookAround.generated.h"

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API UBehLookAround : public UBehavior
{
	GENERATED_BODY()

public:
	UBehLookAround();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	void OnVisibleHuman(AHuman* pHuman);

	FDelegateHandle m_hSeeHuman;
	bool m_bTurn;
};
