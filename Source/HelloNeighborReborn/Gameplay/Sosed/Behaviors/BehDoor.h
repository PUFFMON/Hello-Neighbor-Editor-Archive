#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehDoor.generated.h"

class ADoor;
class UAnimationAsset;

UCLASS()
class HELLONEIGHBORREBORN_API UBehDoor : public UBehavior
{
	GENERATED_BODY()

public:
	UBehDoor();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual bool IsStoppable() override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;
	virtual bool OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation) override;

	ADoor* m_pDoor;
	FVector m_vNear;
	FVector m_vFar;
	uint32 m_nTries;
	float m_fTime;
	int32 m_nKnocks;
	bool m_bDoorActionApplied;
	UAnimationAsset* m_pDoorAnimation;

private:
	void ApplyDoorAction(bool bOpen);
	void UpdateDoorAnimationAction();
	void Begin();
	void StartClose();
	void WalkThrough();
};
