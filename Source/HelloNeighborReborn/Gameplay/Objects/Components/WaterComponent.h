// UWaterComponent: size 0x2B0 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "WaterComponent.generated.h"

class AFlatActor;
class AWater;

// The object entered or left a water (or its ice)
DECLARE_MULTICAST_DELEGATE_OneParam(FWaterEvent, AWater*);

// How an object behaves in water (Reaction): in liquid water it is damped and pushed up below the surface (heavy
// objects weakly, floating ones strongly) or drifts (no gravity below the surface); in ice it is held
UCLASS()
class HELLONEIGHBORREBORN_API UWaterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWaterComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	AFlatActor* GetFlatActor();
	// The owner entered or left a water's liquid or ice (the last water entered counts)
	void JoinWater(AWater* pWater);
	void LeaveWater(AWater* pWater);
	void IceEnter(AWater* pWater);
	void IceExit(AWater* pWater);
	// The state for the owner's mode and the mode of its water
	void Update(EFlatMode FlatMode, EWaterMode WaterMode);

	FWaterEvent OnWaterIn;   // 0xD0
	FWaterEvent OnWaterOut;   // 0x140
	FWaterEvent OnIceIn;   // 0x1B0
	FWaterEvent OnIceOut;   // 0x220

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EWaterReaction Reaction;   // 0x290

	// 0: out of water, 1: held in ice, 2: in liquid water
	int32 m_nState;   // 0x294
	TArray<AWater*> m_Waters;   // 0x298

	// 0x2A8 - 0x2B0: padding
	uint8 Pad_2A8[0x8];

private:
	// Bound to the owner's flat component
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
};
