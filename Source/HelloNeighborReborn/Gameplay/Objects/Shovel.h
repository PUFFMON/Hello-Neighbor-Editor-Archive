// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Shovel.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AShovel : public AFlatActor
{
	GENERATED_BODY()

public:
	AShovel();

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shovel")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shovel")
	UApplyComponent* ApplyComponent;
};
