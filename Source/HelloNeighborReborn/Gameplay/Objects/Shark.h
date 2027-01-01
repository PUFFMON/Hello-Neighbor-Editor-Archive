// AShark: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Shark.generated.h"

class AHuman;
class AWater;
class UStaticMeshComponent;

// A shark in a water (liquid) that it overlaps: held (FM_Hold) at 5 below the surface, it swims around (a new random
// place every 2 s; 120 deg/s, 300/s) and kept within the water; the player in the water (well inside it or at its
// height) is hunted (360 deg/s, 600/s) and caught by its inner box (AHuman::Die)
UCLASS()
class HELLONEIGHBORREBORN_API AShark : public AFlatActor
{
	GENERATED_BODY()

public:
	AShark();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	// The liquid water the shark is in (each tick)
	AWater* m_pWater;   // 0x4D0
	AHuman* m_pHuman;   // 0x4D8
	// Where it swims to
	FVector m_vTarget;   // 0x4E0
	// The time to the next random place
	float m_fTime;   // 0x4EC

private:
	// The first liquid water whose bounds overlap the shark's
	AWater* FindWater();
	// A random place in the water, 50 below its top
	FVector GetRandomLocation();
};
