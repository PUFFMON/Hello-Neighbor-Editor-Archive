// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bucket.generated.h"

class ADoor;
class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABucket : public AFlatActor
{
	GENERATED_BODY()

public:
	ABucket();

	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
	virtual void Destroyed() override;

	/** Puts the bucket above a door. */
	void SetDoor(ADoor* NewDoor);
	void ClearDoor();

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);

	void SaveBucketState(int32 Slot);
	void LoadBucketState(int32 Slot, bool bReset);
	void CompareBucketState(int32 Slot, bool& bSame);
	void SaveBucketGame(FArchive& Ar);
	void LoadBucketGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bucket")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bucket")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bucket")
	ADoor* Door;

	/** The two remembered states, see UHelperComponent. */
	ADoor* SavedDoor[2];
};
