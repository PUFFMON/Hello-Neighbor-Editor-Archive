// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "Raven.generated.h"

class ALockpick;
class UAnimationAsset;
class UProperty;
class USkeletalMeshComponent;
class USphereComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ARaven : public AActor
{
	GENERATED_BODY()

public:
	ARaven();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raven")
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raven")
	USphereComponent* SphereComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raven")
	ALockpick* Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raven")
	UAnimationAsset* GoAwayAnimation;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	bool joinKey;
	bool goAway;
};
