#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehElevator.generated.h"

class ACaller;
class AElevator;
class AOutDoors;

UCLASS()
class HELLONEIGHBORREBORN_API UBehElevator : public UBehavior
{
	GENERATED_BODY()

public:
	UBehElevator();

	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

	AElevator* CheckElevator();
	ACaller* FindCaller(const FVector& vLocation);
	AOutDoors* FindDoors(const FVector& vLocation);

	int32 m_nState;
	FVector m_vLocation;
	FVector m_vStart;
	AOutDoors* m_pOutDoors;
	AElevator* m_pElevator;

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehElevator* FastInit(const FVector& Location);
};
