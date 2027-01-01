// AShovel: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Shovel.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

// Digs a grave (used on its soil)
UCLASS()
class HELLONEIGHBORREBORN_API AShovel : public AFlatActor
{
	GENERATED_BODY()

public:
	AShovel();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};