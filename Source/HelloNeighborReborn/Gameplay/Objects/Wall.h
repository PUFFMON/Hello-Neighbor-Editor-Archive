// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Wall.generated.h"

class UStaticMeshComponent;

enum EWallState
{
	WS_Whole,
	WS_Pushed,
	WS_Loose,
};

/** Piece of a wall that can be knocked out with the drill. */
UCLASS()
class HELLONEIGHBORREBORN_API AWall : public AFlatActor
{
	GENERATED_BODY()

public:
	AWall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Pushes the piece out of the wall. */
	void Push(const FVector& NewDirection);

	virtual bool CanTake() const override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wall")
	UStaticMeshComponent* StaticMeshComponent;

	EWallState State;
	FVector Direction;
	/** How far it was pushed out. */
	float Distance;
	/** Time until the loose piece disappears. */
	float Time;
};
