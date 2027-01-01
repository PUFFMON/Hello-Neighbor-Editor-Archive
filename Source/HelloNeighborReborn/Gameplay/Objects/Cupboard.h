// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/HelpStruct.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Cupboard.generated.h"

class AActor;
class UAnimationAsset;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACupboard : public AFlatActor
{
	GENERATED_BODY()

public:
	ACupboard();
	virtual void RefreshGameData() override;
	virtual bool IsSave() const { return false; }

	UFUNCTION(BlueprintPure, Category = "Cupboard", meta = (DisplayName = "GetDoorState"))
	EDoorState GetDoorState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "Cupboard", meta = (DisplayName = "SetDoorState"))
	void SetDoorState(EDoorState State);

	bool IsOpen() const { return (m_eState == EDoorState::DS_OPEN); }
	bool IsClose() const { return (m_eState == EDoorState::DS_CLOSE); }
	FVector GetPosHidePoint() const { return HidePoint->GetComponentLocation(); }

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeDoorState"))
	void OnChangeDoorState(EDoorState NewState);


private:
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* pSpecialComponent) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard", meta = (DisplayName = "StaticMeshComponent"))
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard", meta = (DisplayName = "HidePoint"))
	USceneComponent* HidePoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard", meta = (DisplayName = "State"))
	EDoorState m_eState;


public:
	// Animations
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard|Animation", meta = (DisplayName = "Open"))
	UAnimationAsset* m_pAnimOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard|Animation", meta = (DisplayName = "Close"))
	UAnimationAsset* m_pAnimClose;

	// Sounds
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard|Sound", meta = (DisplayName = "Open"))
	FSound m_SoundOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cupboard|Sound", meta = (DisplayName = "Close"))
	FSound m_SoundClose;
};
