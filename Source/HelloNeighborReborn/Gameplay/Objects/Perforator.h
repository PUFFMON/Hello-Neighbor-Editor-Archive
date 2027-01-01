// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Perforator.generated.h"

class AActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API APerforator : public AFlatActor
{
	GENERATED_BODY()

public:
	APerforator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perforator")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perforator")
	UApplyComponent* ApplyComponent;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	bool OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};
