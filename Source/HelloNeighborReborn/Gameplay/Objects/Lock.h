// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lock.generated.h"

class ADoor;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALock : public AFlatActor
{
	GENERATED_BODY()

public:
	ALock();

	virtual void BeginPlay() override;

	/** Hangs the lock on a door, or takes it off with nullptr. */
	void SetDoor(ADoor* NewDoor);
	void Unlock();

	void SaveLockState(int32 Slot);
	void LoadLockState(int32 Slot, bool bReset);
	void CompareLockState(int32 Slot, bool& bSame);
	void SaveLockGame(FArchive& Ar);
	void LoadLockGame(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock")
	ADoor* Door;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock")
	FString Code;

	/** The two remembered states, see UHelperComponent. */
	ADoor* SavedDoor[2];
};
