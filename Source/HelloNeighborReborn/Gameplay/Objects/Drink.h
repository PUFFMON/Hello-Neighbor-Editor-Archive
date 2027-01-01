// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Drink.generated.h"

class UAnimationAsset;
class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADrink : public AFlatActor
{
	GENERATED_BODY()

public:
	ADrink();
	virtual void BeginPlay() override;
	bool GetHypnotic() const { return bHypnotic; }
	void SetHypnotic(bool hypnotic);

	// Animations
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drink|Animation", meta = (DisplayName = "Start Drink"))
	UAnimationAsset* m_pAnimStartDrink;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drink|Animation", meta = (DisplayName = "Loop Drink"))
	UAnimationAsset* m_pAnimLoopDrink;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drink|Animation", meta = (DisplayName = "End Drink"))
	UAnimationAsset* m_pAnimEndDrink;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drink")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drink")
	UMaterialInterface* PoisonMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drink")
	bool bHypnotic;


private:
	UPROPERTY()
	UMaterialInterface* HealtyMaterial;
};
