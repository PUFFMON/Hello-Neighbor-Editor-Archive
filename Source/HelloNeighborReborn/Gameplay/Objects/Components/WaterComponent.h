// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "WaterComponent.generated.h"

class AWater;
enum class EFlatMode : uint8;
enum class EWaterMode : uint8;

UENUM(BlueprintType)
enum class EWaterReaction : uint8
{
	WR_Heavy,
	WR_Floating,
	WR_Drifting,
	WR_Ignore,
};

enum EWaterState
{
	WAS_Dry,
	WAS_Frozen,
	WAS_Swimming,
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnWater, AWater*);

/** How an item behaves in water and ice. */
UCLASS()
class HELLONEIGHBORREBORN_API UWaterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWaterComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Called by AWater
	void EnterWater(AWater* Water);
	void LeaveWater(AWater* Water);
	void EnterIce(AWater* Water);
	void LeaveIce(AWater* Water);

	void React(EFlatMode FlatMode, EWaterMode WaterMode);
	void RemoveWater(AWater* Water);

	FOnWater OnEnterWater;
	FOnWater OnLeaveWater;
	/** The water turned into ice. */
	FOnWater OnEnterIce;
	/** The ice is gone. */
	FOnWater OnLeaveIce;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaterComponent")
	EWaterReaction Reaction;

	EWaterState State;
	/** The waters the item is in. */
	TArray<AWater*> Waters;
};
