// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Stand.h"
#include "Cupboard.generated.h"

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API ACupboard : public AStand
{
	GENERATED_BODY()

public:
	ACupboard();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnAction(AActor* User, UPrimitiveComponent* HitComponent) override;

	/** The last player who used it. */
	AHuman* Human;
};
