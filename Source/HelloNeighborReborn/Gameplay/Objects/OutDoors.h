// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "OutDoors.generated.h"

class ANavLinkProxy;
class UStaticMeshComponent;

enum EOutDoorsState
{
	OS_Open,
	OS_Closed,
	OS_Opening,
	OS_Closing,
};

/** The doors of the elevator shaft on one floor. */
UCLASS()
class HELLONEIGHBORREBORN_API AOutDoors : public AFlatActor
{
	GENERATED_BODY()

public:
	AOutDoors();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Called by the elevator. */
	void Open();
	void Close();

	void UpdateNavLink();
	void MoveDoors();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	UStaticMeshComponent* Door1Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	UStaticMeshComponent* Door2Component;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	FVector Door1OpenDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OutDoors")
	FVector Door2OpenDelta;

	/** Way through the open doors. */
	ANavLinkProxy* NavLink;
	EOutDoorsState State;
	/** 0 = open, 1 = closed. */
	float Blend;
	/** Where the two halves are when closed. */
	FVector Door1Start;
	FVector Door2Start;
};
