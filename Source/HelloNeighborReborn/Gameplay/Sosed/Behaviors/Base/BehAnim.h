// UBehAnim: size 0x88 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehAnim.generated.h"

class UAnimationAsset;

// Plays an animation of the Neighbor (single node) a number of times; ends when the mesh is back to its animation
// blueprint; the animation blueprint back afterwards if asked (m_bRestore)
UCLASS()
class HELLONEIGHBORREBORN_API UBehAnim : public UBehavior
{
	GENERATED_BODY()

public:
	UBehAnim();

	virtual void OnStart() override;
	virtual void OnDestroy() override;
	virtual void OnTick(float DeltaTime) override;

	// The animation played (none: FAILED_CODE)
	UAnimationAsset* m_pAnimation;   // 0x78
	// ASosed::ResetAnimation when the behavior ends
	bool m_bRestore;   // 0x80
	// How many times the animation plays (< 0: looping, for ever)
	int32 m_nCount;   // 0x84

};
