// AHypnotic: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Hypnotic.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

// A hypnotic: used on a drink it makes the drink hypnotic and is used up
UCLASS()
class HELLONEIGHBORREBORN_API AHypnotic : public AFlatActor
{
	GENERATED_BODY()

public:
	AHypnotic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);

};
