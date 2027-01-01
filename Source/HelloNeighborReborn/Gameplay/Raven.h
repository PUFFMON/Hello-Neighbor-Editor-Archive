#pragma once

#include "HNTypes.h"
#include "Raven.generated.h"

class ALockpick;
class UAnimationAsset;
class USkeletalMeshComponent;
class USphereComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARaven : public AActor
{
	GENERATED_BODY()

public:
	ARaven();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USphereComponent* SphereComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALockpick* Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* GoAwayAnimation;

	bool m_bKeyAttached;
	bool m_bGoingAway;
};
