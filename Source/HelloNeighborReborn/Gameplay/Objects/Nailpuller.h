// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Nailpuller.generated.h"

class AActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ANailpuller : public AFlatActor
{
	GENERATED_BODY()

public:
	ANailpuller();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nailpuller")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nailpuller")
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nailpuller")
	FSound ActionSound;


private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};
