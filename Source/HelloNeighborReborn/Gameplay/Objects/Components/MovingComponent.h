#pragma once

#include "HNTypes.h"
#include "MovingComponent.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API UMovingComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UMovingComponent(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	int32 m_nMovingState;

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void EventChangeState(EMovingState NewState);

public:
	UFUNCTION(BlueprintPure, Category = "Default")
	EMovingState GetMovingState() const;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void SetMovingState(EMovingState State);
};
