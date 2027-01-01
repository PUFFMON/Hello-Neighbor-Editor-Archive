#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehRunning.generated.h"

class AFlashlight;
class ALock;
class ALockpick;
class FGuiTexture;

UCLASS()
class HELLONEIGHBORREBORN_API UBehRunning : public UBehavior
{
	GENERATED_BODY()

public:
	UBehRunning();

	virtual void OnReturn(EExitCode eExitCode) override;
	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	void Attack();
	void TeleportTo(AActor* pPoint);
	void OnApplyLockpick(ALockpick* pLockpick, ALock* pLock, bool bSuccess);

	int32 m_nState;
	float m_fTime;
	AFlashlight* m_pFlashlight;
	TArray<ALockpick*> m_TriedKeys;
	int32 m_nIndex;
	bool m_bHidden;
	FGuiTexture* m_pFinal;
	FDelegateHandle m_hUseLockpick;

private:
	UFUNCTION()
	void OnMatineeEnd();
};
