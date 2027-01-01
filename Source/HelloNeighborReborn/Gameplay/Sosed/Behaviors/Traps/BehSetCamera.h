// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehSetCamera.generated.h"

class ACamera;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehSetCamera : public UBehavior
{
	GENERATED_BODY()

public:
	UBehSetCamera();

	void Initialize(const FVector& vObservationPoint);
	virtual void OnRelease(EBehaviorExitCode eExitCode) override;

protected:
	virtual void OnStart() override;

private:
	ACamera* m_pCamera;
	FVector m_vObservationPoint;
	FVector m_vInstallPoint;
	FVector m_vNormalInstallPoint;
};
