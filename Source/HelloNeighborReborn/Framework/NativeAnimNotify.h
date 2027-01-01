#pragma once

#include "HNTypes.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "NativeAnimNotify.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UNativeAnimNotify : public UAnimNotify
{
	GENERATED_BODY()

public:
	UNativeAnimNotify(const FObjectInitializer& ObjectInitializer);

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;
};
