#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheckDoor.generated.h"

class ADoor;

UCLASS()
class HELLONEIGHBORREBORN_API UBehCheckDoor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheckDoor();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	ADoor* m_pDoor;
};