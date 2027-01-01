// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Chair.generated.h"

class AActor;
class ADoor;
class UAnimationAsset;
class UApplyComponent;
class UPrimitiveComponent;
class UProperty;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AChair : public AFlatActor
{
	GENERATED_BODY()

public:
	AChair();
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;
	virtual void Grab(AActor* pGrabObject) override;
	ADoor* IsBlockDoor() const { return m_pBlockDoor; }
	void SetDoor(ADoor* pDoor);
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair")
	FLocrot LockDoorDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chair", meta = (DisplayName = "TransformAboutDoor"))
	FTransform m_TransformAboutDoor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimSitDown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimStandUp;


private:
	ADoor* m_pBlockDoor;
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};
