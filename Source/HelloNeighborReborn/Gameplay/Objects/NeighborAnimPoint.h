// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "NeighborAnimPoint.generated.h"

class UAnimationAsset;
class UArrowComponent;
class UBillboardComponent;
class USoundCue;

USTRUCT()
struct FAnimPointParams
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AnimPointParams", meta = (DisplayName = "Animation"))
	UAnimationAsset* Animation;

	// Cycle Counter animation
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AnimPointParams", meta = (DisplayName = "CycleCounter"))
	int32 CycleCounter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AnimPointParams", meta = (DisplayName = "Sound"))
	USoundCue* Sound;

	// reset pose after end animation
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AnimPointParams", meta = (DisplayName = "ResetPose"))
	bool ResetPose;

	FAnimPointParams()
	{
		Animation = nullptr;
		CycleCounter = 1;
		Sound = nullptr;
		ResetPose = true;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API ANeighborAnimPoint : public AActor
{
	GENERATED_BODY()

public:
	ANeighborAnimPoint();
	const TArray<FAnimPointParams>& GetAnimations() const { return Animations; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeighborAnimPoint", meta = (DisplayName = "Animations"))
	TArray<FAnimPointParams> Animations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeighborAnimPoint")
	UBillboardComponent* SpriteComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NeighborAnimPoint")
	UArrowComponent* ArrowComponent;
};
