// UBehCheckDoor: size 0x78 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheckDoor.generated.h"

class ADoor;

// Checks a door: to it, 200 through it (the front side of the door, unless he faces the other way), then looks around
UCLASS()
class HELLONEIGHBORREBORN_API UBehCheckDoor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheckDoor();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	ADoor* m_pDoor;   // 0x70

};