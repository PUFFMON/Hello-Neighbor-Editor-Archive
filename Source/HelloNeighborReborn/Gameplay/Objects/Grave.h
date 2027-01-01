#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Grave.generated.h"

class AMechanic;
class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AGrave : public AFlatActor
{
	GENERATED_BODY()

public:
	AGrave();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void SoilDown();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* ActionBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Soil;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMechanic* LinkMechanic;

	int32 m_nDigs;
};