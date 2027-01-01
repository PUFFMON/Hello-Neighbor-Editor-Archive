// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Bucket.generated.h"

class AActor;
class ADoor;
class UProperty;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABucket : public AFlatActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bucket")
	UStaticMeshComponent* StaticMeshComponent;

	ABucket();
	virtual void Tick(float DeltaTime) override;
	virtual bool IsNeedSave() const override;
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;
	virtual void Grab(AActor* pGrabObject) override;
	ADoor* GetDoor() const { return m_pDoor; }
	void SetDoor(ADoor* pDoor);
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	ADoor* m_pDoor;
	float m_fVelocity;
};
