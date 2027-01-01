#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Perforator.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API APerforator : public AFlatActor
{
	GENERATED_BODY()

public:
	APerforator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);
};
