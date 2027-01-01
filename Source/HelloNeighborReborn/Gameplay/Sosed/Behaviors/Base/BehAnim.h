#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAnim.generated.h"

class UAnimationAsset;

UCLASS()
class HELLONEIGHBORREBORN_API UBehAnim : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAnim();

	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	UAnimationAsset* m_pAnimation;
	bool m_bRestore;
	int32 m_nCount;
};
