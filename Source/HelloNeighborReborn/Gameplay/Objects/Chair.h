// AChair: size 0x560 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Chair.generated.h"

class ADoor;
class UAnimationAsset;
class AFlatActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A chair: applied to a closed door (from its front) it blocks it (ADoor::SetBlockChair), set at m_TransformAboutDoor
// from the door (turned around on doors opening the other way)
UCLASS()
class HELLONEIGHBORREBORN_API AChair : public AFlatActor
{
	GENERATED_BODY()

public:
	AChair();

	virtual void BeginPlay() override;
	virtual void GoToInventory(AHuman* pHuman) override;

	// Blocks a door (fixed at the door) or none (the door's own SetBlockChair updates its nav link)
	void SetDoor(ADoor* pDoor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLocrot LockDoorDelta;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTransform m_TransformAboutDoor;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSitDown;   // 0x530

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimStandUp;   // 0x538

	// Door per placement slot
	ADoor* trueDoor[2];   // 0x540
	// The door it blocks
	ADoor* m_pDoor;   // 0x550

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

};