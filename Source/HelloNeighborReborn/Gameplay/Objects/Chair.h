// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Chair.generated.h"

class ADoor;
class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AChair : public AFlatActor
{
	GENERATED_BODY()

public:
	AChair();

	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
	virtual void Destroyed() override;

	/** Puts the chair under the handle of a door. */
	void SetDoor(ADoor* NewDoor);
	void ClearDoor();

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);
	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);

	void SaveChairState(int32 Slot);
	void LoadChairState(int32 Slot, bool bReset);
	void CompareChairState(int32 Slot, bool& bSame);
	void SaveChairGame(FArchive& Ar);
	void LoadChairGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	ADoor* Door;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	FLocrot LockDoorDelta;

	/** The two remembered states, see UHelperComponent. */
	ADoor* SavedDoor[2];
};
