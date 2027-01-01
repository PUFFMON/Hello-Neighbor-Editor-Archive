// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Parrot.generated.h"

class AHuman;
class UAnimationAsset;
class UAudioComponent;
class USkeletalMeshComponent;
class UStaticMeshComponent;

USTRUCT()
struct FParrotAnimations
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* RandIdle1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* RandIdle2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* RandIdle3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Idle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Croaks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimationAsset* Seen;

};

UCLASS()
class HELLONEIGHBORREBORN_API AParrot : public AFlatActor
{
	GENERATED_BODY()

public:
	AParrot();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	FSound NotSeeSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	FSound NotSeeSound2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	FSound NotSeeSound3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parrot")
	FParrotAnimations Animations;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	enum E_STATE
	{
		ES_NONE,
		ES_EYE_TO_EYE,
	};

private:
	E_STATE state;
	AHuman* pHuman;
	float viewTimer;
	float checkTimer;
	bool detect;
	int32 shoutsCount;
	void PlayRandIdle();
};
