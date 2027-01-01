// ABucket: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bucket.generated.h"

class ADoor;
class UStaticMeshComponent;

// A bucket the Neighbor sets on a door (ADoor::SetBucket, the blueprint places it): it comes off the door when it moves
// with the player in sight within 200, or when it comes to rest
UCLASS()
class HELLONEIGHBORREBORN_API ABucket : public AFlatActor
{
	GENERATED_BODY()

public:
	ABucket();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void GoToInventory(AHuman* pHuman) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	// Door per placement slot
	ADoor* trueDoor[2];   // 0x4D8
	// The door it is on
	ADoor* m_pDoor;   // 0x4E8
	// Its speed the tick before
	float m_fLastSpeed;   // 0x4F0

private:
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

};