// UMovingComponent: size 0x6E0 in the original build, class flags 0x20B01080, config Engine

#pragma once

#include "HNTypes.h"
#include "MovingComponent.generated.h"

// A static mesh with an open/close state the blueprints drive
UCLASS()
class HELLONEIGHBORREBORN_API UMovingComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UMovingComponent(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// EMovingState (4 bytes in the original)
	int32 m_nMovingState;   // 0x6D0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventChangeState(EMovingState NewState);   // flags 0x08020800, parms 0x1

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	EMovingState GetMovingState() const;   // flags 0x54020401, parms 0x1

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetMovingState(EMovingState State);   // flags 0x04020401, parms 0x1
};
