// AElevator: size 0x5A0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Elevator.generated.h"

class AFloors;
class ANavLinkProxy;
class AOutDoors;
class UStaticMeshComponent;

// An elevator: called to a floor it closes its doors (and the floor's), moves at 100 units/s, then opens them
UCLASS()
class HELLONEIGHBORREBORN_API AElevator : public AElectric
{
	GENERATED_BODY()

public:
	AElevator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Goes to a floor (opens the doors when already there)
	void Call(int32 NewFloor);
	// Is at a floor at once
	void CallInstantly(int32 NewFloor);
	// Stopped at a floor (m_nArrived)
	bool IsFinished();
	// Moving to a floor
	bool IsMoving();
	// The navigation links between every two floors through the elevator (none yet: built; never called)
	void FillNavLinks();
	// Destroys the navigation links (never called)
	void EmptyNavLinks();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door1Component;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door2Component;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<float> FloorHeights;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AOutDoors*> FloorDoors;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door1OpenDelta;   // 0x510

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door2OpenDelta;   // 0x51C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LiftCenter;   // 0x528

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector PanelDeltaLocation;   // 0x534

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator PanelDeltaRotation;   // 0x540

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFloors> PanelClass;   // 0x550

	// FillNavLinks
	TArray<ANavLinkProxy*> m_NavLinks;   // 0x558
	// 1: stopped at m_nFloor, 0: moving to m_nTargetFloor
	int32 m_nArrived;   // 0x568
	// The doors: 0 open, 1 closed, 2 opening, 3 closing
	int32 m_nDoorState;   // 0x56C
	int32 m_nFloor;   // 0x570
	int32 m_nTargetFloor;   // 0x574
	// 0: open .. 1: closed
	float m_fDoorProgress;   // 0x578
	// The closed relative locations of the doors
	FVector m_vDoor1Start;   // 0x57C
	FVector m_vDoor2Start;   // 0x588

};
