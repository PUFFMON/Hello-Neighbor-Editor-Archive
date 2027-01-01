// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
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
	TSubclassOf<AFloors> PanelClass;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void Call(int32 floor);
	void CallNow(int32 floor);
	bool IsFloored();
	bool IsMoving();
	bool IsOpening();
	bool isClosing();

private:
	TArray<ANavLinkProxy*> PathProxys;

public:
	enum E_STATE
	{
		ES_MOVE,
		ES_NONE,
	};

private:
	E_STATE state;

public:
	enum E_DOORS_STATE
	{
		EDR_OPENED,
		EDR_CLOSED,
		EDR_OPENING,
		EDR_CLOSING,
	};

private:
	E_DOORS_STATE doorsState;
	int32 curFloor;
	int32 targetFloor;
	float doorsAlpha;
	FVector door1CloseLocation;
	FVector door2CloseLocation;
	void OpenDoors();
	void CloseDoors();
	bool IsDoorsClosed();
	bool IsDoorsOpened();
	FVector CastDown(const FVector& location);
	void ElectricityOn();
	void ElectricityOff();
};
