// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Electric.h"
#include "Train.generated.h"

class ACharacter;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class ETrainMove : uint8
{
	TM_STOP UMETA(DisplayName = "Stop"),
	TM_FORWARD UMETA(DisplayName = "Forward"),
	TM_BACK UMETA(DisplayName = "Back"),
};

UENUM(BlueprintType)
enum class ETrainState : uint8
{
	OPENDOOR UMETA(DisplayName = "OpenDoor"),
	WAIT UMETA(DisplayName = "Wait"),
	CLOSEDOOR UMETA(DisplayName = "CloseDoor"),
	MOVING UMETA(DisplayName = "Moving"),
	BRAKING UMETA(DisplayName = "Braking"),
};

UCLASS()
class HELLONEIGHBORREBORN_API ATrain : public AElectric
{
	GENERATED_BODY()

public:
	ATrain();
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;

	UFUNCTION(BlueprintPure, Category = "Train", meta = (DisplayName = "GetMoveState"))
	ETrainMove GetMoveState() const { return m_eMoveState; }

	UFUNCTION(BlueprintCallable, Category = "Train", meta = (DisplayName = "SetMoveState"))
	void SetMoveState(ETrainMove State, ACharacter* Character);

	UFUNCTION(BlueprintPure, Category = "Train", meta = (DisplayName = "GetTrainState"))
	ETrainState GetTrainState() const { return m_eTrainState; }

	UFUNCTION(BlueprintCallable, Category = "Train", meta = (DisplayName = "SetTrainState"))
	void SetTrainState(ETrainState State, ACharacter* Character);


protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeMoveState"))
	void OnChangeMoveState(ETrainMove NewState);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeTrainState"))
	void OnChangeTrainState(ETrainState NewState);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Train", meta = (DisplayName = "StaticMesh"))
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Train", meta = (DisplayName = "MoveState"))
	ETrainMove m_eMoveState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Train", meta = (DisplayName = "TrainState"))
	ETrainState m_eTrainState;

	float m_fWaitTimeCloseDoor;
};
