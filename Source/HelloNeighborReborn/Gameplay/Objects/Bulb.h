#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Bulb.generated.h"

class ABulbHolder;
class UApplyComponent;
class ULightComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABulb : public AElectric
{
	GENERATED_BODY()

public:
	ABulb();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void PostBeginPlay() override;
	virtual void ChangeConnection() override;

	void SetBulbHolder(ABulbHolder* pHolder);
	bool IsSosedInLight();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABulbHolder* BulbHolder;

	ABulbHolder* trueBulbHolder[2];
	bool m_bTicked;
	TArray<FVector> m_Points;

private:
	void CalculateLight();
	void OffLight();
	void OnLight();
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void GetLight(ULightComponent*& pLight);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void LightOff();

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void LightOn();
};
