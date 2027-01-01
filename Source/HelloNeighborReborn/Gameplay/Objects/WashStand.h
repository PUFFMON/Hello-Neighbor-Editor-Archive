// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/FlatActor.h"
#include "WashStand.generated.h"

class ACharacter;
class UAnimNotify;
class UAnimSequenceBase;
class UAnimationAsset;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AWashStand : public AFlatActor
{
	GENERATED_BODY()

public:
	AWashStand();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category = "WashStand", meta = (DisplayName = "GetWaterTapState"))
	ETumblerState GetWaterTapState() const { return m_eWaterTapState; }

	UFUNCTION(BlueprintCallable, Category = "WashStand", meta = (DisplayName = "SetWaterTapState"))
	void SetWaterTapState(ETumblerState State, ACharacter* Character);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WashStand")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation", meta = (DisplayName = "WashStart"))
	UAnimationAsset* AnimWashStart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation", meta = (DisplayName = "WashLoop"))
	UAnimationAsset* AnimWashLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation", meta = (DisplayName = "WashEnd"))
	UAnimationAsset* AnimWashEnd;

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void EventAnimNotify(const UAnimNotify* AnimNotify, UAnimSequenceBase* Animation);


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeWaterTapState"))
	void OnChangeWaterTapState(ETumblerState NewState);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WashStand", meta = (DisplayName = "WaterTapState"))
	ETumblerState m_eWaterTapState;
};
