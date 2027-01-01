// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/Electric.h"
#include "RifleStand.generated.h"

class UStaticMeshComponent;

/** A lamp or the scoreboard of the shooting range, flickering when it is switched on. */
struct FRifleStandItem
{
	AElectric* Item;

	/** 1 = on for a moment, 2 = waits for the next time, 0 = done. */
	int32 State;

	/** How often it still flickers. */
	int32 Count;
	float Time;
};

/** Switches the shooting range on as long as the rifle lies on it. */
UCLASS()
class HELLONEIGHBORREBORN_API ARifleStand : public AElectric
{
	GENERATED_BODY()

public:
	ARifleStand();
	virtual void Tick(float DeltaSeconds) override;

	void OnTurnOn();
	void OnTurnOff();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleStand")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleStand")
	FLocrot RiffleDelta;

	TArray<FRifleStandItem> Items;
};
