// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "SchoolBoard.generated.h"

class AChildPapep;
class AHuman;
class UBoxComponent;
class UStaticMeshComponent;

USTRUCT(BlueprintType)
struct FPaperDropData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PaperDropData")
	TSubclassOf<class AChildPapep> Class;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PaperDropData")
	float Speed;

	FPaperDropData()
	{
		Speed = 0.0f;
	}
};

/**
 * The blackboard of the school. While the player looks at it, the pupils throw paper, unless a dummy stands in for the teacher.
 * The right magnets in the three slots give the rifle.
 */
UCLASS()
class HELLONEIGHBORREBORN_API ASchoolBoard : public AFlatActor
{
	GENERATED_BODY()

public:
	ASchoolBoard();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UBoxComponent* Slot1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	FString Slot1Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UBoxComponent* Slot2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	FString Slot2Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UBoxComponent* Slot3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	FString Slot3Key;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UBoxComponent* BoardZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UBoxComponent* DropZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	UBoxComponent* TeacherZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	TArray<FPaperDropData> Drops;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SchoolBoard")
	TSubclassOf<class AFlatActor> RewardClass;

	/** Always 0. */
	int32 Unknown_470;

	/** Time until the next paper. */
	float Time;

	/** The player of this level. */
	AHuman* Human;

	/** When there are more than 15, the oldest ones disappear. */
	TArray<AChildPapep*> Papers;
	float DummyTime;

	/** A dummy stands in TeacherZone. */
	bool bDummy;

private:
	/** The right magnets are in the slots, and the reward was not given yet. */
	bool IsSolved() const;
	bool HasMagnet(const UBoxComponent* Slot, const FString& Key) const;
	void GiveReward();
	void ThrowPaper();
};
