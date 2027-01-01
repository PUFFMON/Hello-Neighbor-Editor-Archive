// ARaven: size 0x3B0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Raven.generated.h"

class ALockpick;
class UAnimationAsset;
class USkeletalMeshComponent;
class USphereComponent;

// A raven holding a key in its beak (socket "key"): an object thrown at it (faster than 100) makes it drop the key and
// fly away (GoAwayAnimation, then hidden)
UCLASS()
class HELLONEIGHBORREBORN_API ARaven : public AActor
{
	GENERATED_BODY()

public:
	ARaven();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USphereComponent* SphereComponent;   // 0x390

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALockpick* Key;   // 0x398

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* GoAwayAnimation;   // 0x3A0

	bool m_bKeyAttached;   // 0x3A8
	bool m_bGoingAway;   // 0x3A9

};
