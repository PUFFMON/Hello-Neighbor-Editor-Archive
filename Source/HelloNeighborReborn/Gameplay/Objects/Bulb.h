// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Objects/Electric.h"
#include "Bulb.generated.h"

class AActor;
class ABulbHolder;
class AFlatActor;
class UApplyComponent;
class ULightComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABulb : public AElectric
{
	GENERATED_BODY()

public:
	ABulb();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void PostBeginPlay() override;
	virtual void ChangeConnection() override;
	void SetBulbHolder(ABulbHolder* _BulbHolder);
	bool IsSosedVisible();
	void OnLight();
	void OffLight();
	const TArray<FVector>& GetBoundBoxLight() const { return m_BoundBoxLight; }
	void CalculateBoundBox();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bulb")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bulb")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bulb")
	ABulbHolder* BulbHolder;

	UFUNCTION(BlueprintImplementableEvent, Category = "Bulb")
	void LightOn();

	UFUNCTION(BlueprintImplementableEvent, Category = "Bulb")
	void LightOff();

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "BulbHolder")
	void GetLight(ULightComponent*& Light);


private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
	bool m_bStartGame;
	TArray<FVector> m_BoundBoxLight;
};
