// AOutDoors: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "OutDoors.generated.h"

class ANavLinkProxy;
class UStaticMeshComponent;

// The doors of an elevator shaft at a floor (opened and closed by the elevator); open, they link the navigation
// through them
UCLASS()
class HELLONEIGHBORREBORN_API AOutDoors : public AFlatActor
{
	GENERATED_BODY()

public:
	AOutDoors();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// The navigation link through the open doors (spawned once)
	void UpdateNavigation();
	// Closed (m_nState 1)
	bool IsClosed();
	// Closing (m_nState 3)
	bool IsClosing();
	// Open (m_nState 0)
	bool IsOpen();
	// Opening (m_nState 2)
	bool IsOpening();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door1Component;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Door2Component;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door1OpenDelta;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Door2OpenDelta;   // 0x4EC

	ANavLinkProxy* m_pNavLink;   // 0x4F8
	// 0: open, 1: closed, 2: opening, 3: closing
	int32 m_nState;   // 0x500
	// 0: open .. 1: closed
	float m_fProgress;   // 0x504
	// The closed relative locations of the doors
	FVector m_vDoor1Start;   // 0x508
	FVector m_vDoor2Start;   // 0x514

};
