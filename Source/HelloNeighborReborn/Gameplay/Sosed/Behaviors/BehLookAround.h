// UBehLookAround: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehLookAround.generated.h"

class AHuman;

// Looks around (the animation; with m_bTurn he turns around and looks again); seeing the player breaks it off with
// what lies above it
UCLASS()
class HELLONEIGHBORREBORN_API UBehLookAround : public UBehavior
{
	GENERATED_BODY()

public:
	UBehLookAround();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	// ASosed::OnSeeHuman: the behaviors from the top down to this one break off (BREAK_CODE)
	void OnVisibleHuman(AHuman* pHuman);

	FDelegateHandle m_hSeeHuman;   // 0x78
	// Turns around after the first look and looks again
	bool m_bTurn;   // 0x80

};
