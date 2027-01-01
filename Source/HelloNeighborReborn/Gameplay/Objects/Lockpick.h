// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Lockpick.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALockpick : public AFlatActor
{
	GENERATED_BODY()

public:
	ALockpick();

	bool OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lockpick")
	FString Code;
};
