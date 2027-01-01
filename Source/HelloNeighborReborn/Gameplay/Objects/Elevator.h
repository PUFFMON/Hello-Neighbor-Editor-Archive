#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Elevator.generated.h"

class AFloors;
class ANavLinkProxy;
class AOutDoors;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AElevator : public AElectric
{
	GENERATED_BODY()

public:
	AElevator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void Call(int32 NewFloor);
	void CallInstantly(int32 NewFloor);
	bool IsFinished();
	bool IsMoving();
	void FillNavLinks();
	void EmptyNavLinks();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<float> FloorHeights;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AOutDoors*> FloorDoors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door1OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door2OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LiftCenter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector PanelDeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator PanelDeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AFloors> PanelClass;

	TArray<ANavLinkProxy*> m_NavLinks;
	int32 m_nArrived;
	int32 m_nDoorState;
	int32 m_nFloor;
	int32 m_nTargetFloor;
	float m_fDoorProgress;
	FVector m_vDoor1Start;
	FVector m_vDoor2Start;
};
