// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bed.generated.h"

class AHuman;
class UActionComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABed : public AFlatActor
{
	GENERATED_BODY()

public:
	ABed();

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	/** Are the feet of the player no higher than 20 above the bed? */
	bool CanLieDown(const AHuman* Human) const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bed")
	bool bPlayerBed;
};
