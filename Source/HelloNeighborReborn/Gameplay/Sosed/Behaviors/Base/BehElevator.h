// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehElevator.generated.h"

class ACaller;
class AElevator;
class AOutDoors;

UCLASS(BlueprintType, Blueprintable)
class HELLONEIGHBORREBORN_API UBehElevator : public UBehavior
{
	GENERATED_BODY()

public:
	UBehElevator();

	UFUNCTION(BlueprintCallable, Category = "Behavior")
	UBehElevator* FastInit(const FVector& Location);


protected:
	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

public:
	enum E_STATE
	{
		ES_CALLER,
		ES_RETURN,
		ES_WAIT,
		ES_LIFT,
		ES_ELEVATOR,
		ES_ELEVATOR2,
		ES_MOVE,
		ES_WAIT2,
		ES_OUT_GOOD,
		ES_OUT_BAD,
	};

private:
	E_STATE state;
	FVector tgrLocation;
	FVector srcLocation;
	AOutDoors* pWaitDoors;
	AElevator* pElevator;
	ACaller* FindCaller(const FVector& location);
	AOutDoors* FindOutDoors(const FVector& location);
	AElevator* CheckInElevator();
};
