#pragma once

#include "HNTypes.h"
#include "WaterComponent.generated.h"

class AFlatActor;
class AWater;

DECLARE_MULTICAST_DELEGATE_OneParam(FWaterEvent, AWater*);

UCLASS()
class HELLONEIGHBORREBORN_API UWaterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWaterComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	AFlatActor* GetFlatActor();
	void JoinWater(AWater* pWater);
	void LeaveWater(AWater* pWater);
	void IceEnter(AWater* pWater);
	void IceExit(AWater* pWater);
	void Update(EFlatMode FlatMode, EWaterMode WaterMode);

	FWaterEvent OnWaterIn;
	FWaterEvent OnWaterOut;
	FWaterEvent OnIceIn;
	FWaterEvent OnIceOut;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EWaterReaction Reaction;

	int32 m_nState;
	TArray<AWater*> m_Waters;

	uint8 Pad_2A8[0x8];

private:
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
};
