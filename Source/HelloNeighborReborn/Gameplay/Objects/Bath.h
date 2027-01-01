// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Bath.generated.h"

class ACharacter;
class UAnimNotify;
class UAnimSequenceBase;
class UAnimationAsset;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABath : public AFlatActor
{
	GENERATED_BODY()

public:
	ABath();

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void EventAnimNotify(const UAnimNotify* AnimNotify, UAnimSequenceBase* Animation);

	UFUNCTION(BlueprintPure, Category = "Bath", meta = (DisplayName = "GetWaterTapState"))
	ETumblerState GetWaterTapState() const { return m_eWaterTapState; }

	UFUNCTION(BlueprintCallable, Category = "Bath", meta = (DisplayName = "SetWaterTapState"))
	void SetWaterTapState(ETumblerState State, ACharacter* Character);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Bath")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimBathWash;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimBathIn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimBathOut;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimBathOpenTap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimBathCloseTap;


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeWaterTapState"))
	void OnChangeWaterTapState(ETumblerState NewState);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bath", meta = (DisplayName = "WaterTapState"))
	ETumblerState m_eWaterTapState;
};
