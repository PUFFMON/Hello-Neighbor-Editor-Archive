// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void FastInit(const FVector& vLocation);
	void FastInit2(AFlatActor* pObject, const FVector* pLocation);
	void FastInit3(AWindow* pWindow, const FVector& soundLocation);

protected:
	virtual void OnStart() override;
	virtual void OnDestroy() override;

private:
	AFlatActor* m_pObject;
	AWindow* m_pWindow;
	FVector m_vLocation;
	bool pushHead;
};
