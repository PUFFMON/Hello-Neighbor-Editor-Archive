// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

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

	void Dig();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	UBoxComponent* ActionBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	UStaticMeshComponent* Soil;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grave")
	AMechanic* LinkMechanic;

	/** How often it was dug. With the fourth time the grave is open. */
	int32 Digs;
};
