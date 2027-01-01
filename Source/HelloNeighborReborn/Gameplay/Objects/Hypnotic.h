// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Hypnotic.generated.h"

class AActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AHypnotic : public AFlatActor
{
	GENERATED_BODY()

public:
	AHypnotic();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hypnotic")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hypnotic")
	UApplyComponent* ApplyComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};
