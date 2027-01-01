// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Elevator.generated.h"

class ANavLinkProxy;
class AFloors;
class AOutDoors;
class UStaticMeshComponent;

enum EElevatorDoorState
{
	ED_Open,
	ED_Closed,
	ED_Opening,
	ED_Closing,
};

UCLASS()
class HELLONEIGHBORREBORN_API AElevator : public AElectric
{
	GENERATED_BODY()

public:
	AElevator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void MoveTo(int32 Floor);

	void OnSetOn();
	void OnSetOff();
	void SetLinksEnabled(bool bEnabled);
	void SpawnNavLinks();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	UStaticMeshComponent* Door1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	UStaticMeshComponent* Door2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	TArray<float> FloorHeights;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	TArray<AOutDoors*> FloorDoors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	FVector Door1OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	FVector Door2OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	FVector LiftCenter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	FVector PanelDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	FRotator PanelDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Elevator")
	TSubclassOf<class AFloors> PanelClass;

	/** Ways between the floors. */
	TArray<ANavLinkProxy*> NavLinks;
	/** 0 = on its way, 1 = it has arrived. */
	int32 bArrived;
	EElevatorDoorState DoorState;
	int32 CurrentFloor;
	int32 TargetFloor;
	/** 0 = open, 1 = closed. */
	float DoorBlend;
	/** Where the two door halves are when closed. */
	FVector Door1Start;
	FVector Door2Start;
};
