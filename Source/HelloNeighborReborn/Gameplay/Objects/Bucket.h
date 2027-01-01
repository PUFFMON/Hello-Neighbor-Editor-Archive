#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bucket.generated.h"

class ADoor;
class ASosed;
class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABucket : public AFlatActor
{
	GENERATED_BODY()

public:
	ABucket();

	virtual void BeginPlay() override;
	virtual void GoToInventory(AHuman* pHuman) override;

	void SetDoor(ADoor* pDoor);
	void Fall(AHuman* pHuman);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;

	UPROPERTY(EditAnywhere)
	FLocrot DoorDelta;

	ADoor* trueDoor[2];

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
