// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "RifleTube.generated.h"

class UAnimationAsset;
class UBoxComponent;
class USkeletalMeshComponent;

/** An item that lies in the forbidden zone and is sucked in, then comes out on the other side. */
struct FTubeReturn
{
	/** 0 = flies to the tube, 1 = shrinks, 2 = inside, 3 = grows. */
	int32 State;
	FVector Scale;
	AFlatActor* Item;
	float Time;
};

struct FTubeAward
{
	/** 0 = waits, 1 = grows. */
	int32 State;
	AFlatActor* Item;
	float Time;
};

/** The tube of the shooting range. Gives the awards and brings back what was thrown behind the counter. */
UCLASS()
class HELLONEIGHBORREBORN_API ARifleTube : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifleTube();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void GiveAward(TSubclassOf<AFlatActor> AwardClass);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleTube")
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleTube")
	UBoxComponent* DangerZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleTube")
	UBoxComponent* OutZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleTube")
	UBoxComponent* InZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleTube")
	UAnimationAsset* AnimationReturn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleTube")
	UAnimationAsset* AnimationAward;

	TArray<FTubeReturn> Returns;
	TArray<FTubeAward> Awards;

	/** Time until it looks again for items in DangerZoneBox. */
	float CheckTime;

private:
	void PlayTubeAnimation(UAnimationAsset* Animation);

	/** Returns true when the item can be forgotten. */
	bool TickReturn(FTubeReturn& Return, float DeltaSeconds);
	bool TickAward(FTubeAward& Award, float DeltaSeconds);
	void CheckDangerZone();
};
