// ADrink: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Drink.generated.h"

class UAnimationAsset;
class UMaterialInterface;
class UStaticMeshComponent;

// A drink: made hypnotic with a hypnotic (the poison material); the Neighbor plays its animations drinking it
UCLASS()
class HELLONEIGHBORREBORN_API ADrink : public AFlatActor
{
	GENERATED_BODY()

public:
	ADrink();

	virtual void BeginPlay() override;

	// Makes the drink hypnotic (the poison material) or healthy
	void SetHypnotic(bool bNewHypnotic);
	bool IsHypnotic() const { return bHypnotic; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimStartDrink;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimLoopDrink;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* m_pAnimEndDrink;   // 0x4E0

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* PoisonMaterial;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHypnotic;   // 0x4F8 mask 0xFF

private:
	UPROPERTY()
	UMaterialInterface* HealtyMaterial;   // 0x500


};