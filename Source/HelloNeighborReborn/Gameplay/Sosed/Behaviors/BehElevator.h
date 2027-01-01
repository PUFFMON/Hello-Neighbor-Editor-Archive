// UBehElevator: size 0xA8 in the original build, class flags 0x20100080, config Engine

#pragma once

#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "BehElevator.generated.h"

class ACaller;
class AElevator;
class AOutDoors;

// Rides an elevator to the floor of a location: calls it with the nearest call button, waits for the doors, keeps
// the Neighbor on the cabin's floor while it moves, then leaves through the doors of the location's floor.
//
// Its own state (m_nState hides UBehavior::m_nState, which stays 0): 0 at the call button, 1 called, 2 waiting for
// the doors, 4 in the cabin: off to the floor, 6 riding, 7 arrived, 8 the right floor, 9 another floor.
// The states that wait for a child (0, 1, 8, 9) read GetChildBehavior(), which is always null.
UCLASS()
class HELLONEIGHBORREBORN_API UBehElevator : public UBehavior
{
	GENERATED_BODY()

public:
	UBehElevator();

	virtual void OnStart() override;
	virtual void OnTick(float DeltaTime) override;

	// The elevator whose cabin the Neighbor is in
	AElevator* CheckElevator();
	// The call button nearest to a location
	ACaller* FindCaller(const FVector& vLocation);
	// The outer doors nearest to a location
	AOutDoors* FindDoors(const FVector& vLocation);

	int32 m_nState;   // 0x78
	// Where he goes
	FVector m_vLocation;   // 0x7C
	// Where he stood when the behavior began
	FVector m_vStart;   // 0x88
	// The doors of the floor he called the elevator at
	AOutDoors* m_pOutDoors;   // 0x98
	AElevator* m_pElevator;   // 0xA0


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	UBehElevator* FastInit(const FVector& Location);   // flags 0x04C20401, parms 0x18
};
