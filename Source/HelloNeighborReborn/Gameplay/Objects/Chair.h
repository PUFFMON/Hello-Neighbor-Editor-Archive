#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Chair.generated.h"

class ADoor;
class UAnimationAsset;
class AFlatActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AChair : public AFlatActor
{
	GENERATED_BODY()

public:
	AChair();

	virtual void BeginPlay() override;
	virtual void GoToInventory(AHuman* pHuman) override;

	void SetDoor(ADoor* pDoor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ADoor* Door;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLocrot LockDoorDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTransform m_TransformAboutDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSitDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimStandUp;

	ADoor* trueDoor[2];

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};