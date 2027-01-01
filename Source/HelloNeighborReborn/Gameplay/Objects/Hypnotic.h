#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Hypnotic.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AHypnotic : public AFlatActor
{
	GENERATED_BODY()

public:
	AHypnotic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};
