// UNativeAnimNotify: size 0x38 in the original build (Shipping), class flags 0x20112080, config Engine

#pragma once

#include "HNTypes.h"
#include "Animation/AnimNotifies/AnimNotify.h"   // (UE 4.13's Engine.h no longer includes it)
#include "NativeAnimNotify.generated.h"

// An animation notify the Neighbor's behaviors react to
UCLASS()
class HELLONEIGHBORREBORN_API UNativeAnimNotify : public UAnimNotify
{
	GENERATED_BODY()

public:
	UNativeAnimNotify(const FObjectInitializer& ObjectInitializer);

	// Passes the notify on to the Neighbor's behaviors
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;

};
