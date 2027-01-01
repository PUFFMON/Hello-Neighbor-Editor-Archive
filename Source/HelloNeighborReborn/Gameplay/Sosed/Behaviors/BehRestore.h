#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRestore.generated.h"

class AFlatActor;

UCLASS()
class HELLONEIGHBORREBORN_API UBehRestore : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRestore();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;

	AFlatActor* m_pObject;
};
