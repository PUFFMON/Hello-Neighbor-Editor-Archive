// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDoor.generated.h"

class ADoor;
class UAnimNotify;
class UAnimSequenceBase;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehDoor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDoor();

	virtual void OnRelease(EBehaviorExitCode eExitCode) override;
	void Initialize(ADoor* pDoor);

protected:
	virtual void OnTick(float DeltaTime) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual bool OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation) override;
	virtual bool IsSelfInterruptable() override;

private:
	void OpenDoor();
	void CloseDoor();
	ADoor* m_pDoor;
	FVector m_vStartPoint;
	FVector m_vEndPoint;
	uint32 m_nCountOpening;
	float m_fTimerWaiting;
	int32 count;
	bool m_bMoveToNextPoint;
};
