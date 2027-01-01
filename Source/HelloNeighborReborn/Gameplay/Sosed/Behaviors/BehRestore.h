// UBehRestore: size 0x80 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRestore.generated.h"

class AFlatActor;

// Puts an object back in its place (placement slot 0): taken first unless he carries it, set down there, the slot's
// transform applied and saved again
UCLASS()
class HELLONEIGHBORREBORN_API UBehRestore : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRestore();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AFlatActor* m_pObject;   // 0x78

};
