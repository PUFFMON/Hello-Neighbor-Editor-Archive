// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Ladder.generated.h"

class ACharacter;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALadder : public AFlatActor
{
	GENERATED_BODY()

public:
	ALadder();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "SetMovementFrontValue"))
	void SetMovementFrontValue(float Value, ACharacter* Character);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "SetMovementRightValue"))
	void SetMovementRightValue(float Value, ACharacter* Character);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "Jump"))
	void Jump(ACharacter* Character);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ladder")
	UStaticMeshComponent* StaticMeshComponent;
};
