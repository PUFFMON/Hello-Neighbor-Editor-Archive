#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehCheck.generated.h"

class AFlatActor;
class AWindow;

UCLASS()
class HELLONEIGHBORREBORN_API UBehCheck : public UBehavior
{
	GENERATED_BODY()

public:
	UBehCheck();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;

	void FastCheck(AFlatActor* pTarget, const FVector* pLocation);

	AFlatActor* m_pTarget;
	AWindow* m_pWindow;
	FVector m_vLocation;
	bool m_bFound;
};