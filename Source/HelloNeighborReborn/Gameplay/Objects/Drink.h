#pragma once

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

	void SetHypnotic(bool bNewHypnotic);
	bool IsHypnotic() const { return bHypnotic; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* PoisonMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHypnotic;

private:
	UPROPERTY()
	UMaterialInterface* HealtyMaterial;
};