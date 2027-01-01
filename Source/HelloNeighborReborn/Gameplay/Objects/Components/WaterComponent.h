// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "WaterComponent.generated.h"

class AFlatActor;
class AWater;

UENUM(BlueprintType)
enum class EWaterReaction : uint8
{
	WR_Heavy UMETA(DisplayName = "Heavy"),
	WR_Floating UMETA(DisplayName = "Floating"),
	WR_Drifting UMETA(DisplayName = "Drifting"),
	WR_Ignore UMETA(DisplayName = "Ignore"),
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UWaterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWaterComponent();

	DECLARE_MULTICAST_DELEGATE_OneParam(FWaterEvent, AWater*);
	FWaterEvent OnLiquidBeginDelegate;
	FWaterEvent OnLiquidEndDelegate;
	FWaterEvent OnIceBeginDelegate;
	FWaterEvent OnIceEndDelegate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Water")
	EWaterReaction Reaction;

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void LiquidBegin(AWater* pWater);
	void LiquidEnd(AWater* pWater);
	void IceBegin(AWater* pWater);
	void IceEnd(AWater* pWater);
	AFlatActor* GetFlatActor();
	bool IsSwimming();
	enum E_STATE
	{
		ES_NONE,
		ES_HOLD,
		ES_SWIM,
	};

private:
	E_STATE state;
	TArray<AWater*> waters;
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
	void Update(EFlatMode flatMode, EWaterMode waterMode);
};
