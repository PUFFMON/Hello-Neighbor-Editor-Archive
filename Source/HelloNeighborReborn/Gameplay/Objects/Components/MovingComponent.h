// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "MovingComponent.generated.h"

UENUM(BlueprintType)
enum class EMovingState : uint8
{
	MS_OPEN UMETA(DisplayName = "Open"),
	MS_CLOSE UMETA(DisplayName = "Close"),
	MS_OPENING UMETA(DisplayName = "Opening"),
	MS_CLOSING UMETA(DisplayName = "Closing"),
};

UCLASS(ClassGroup = (Custom), hidecategories = (Object, Activation, "Components|Activation", Trigger), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UMovingComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UMovingComponent(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintPure, Category = "MovingComponent")
	EMovingState GetMovingState() const { return m_eState; }

	UFUNCTION(BlueprintCallable, Category = "MovingComponent")
	void SetMovingState(EMovingState State);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void EventChangeState(EMovingState NewState);


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MovingComponent", meta = (DisplayName = "State"))
	EMovingState m_eState;
};
