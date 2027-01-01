// ANailpuller: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Nailpuller.generated.h"

class AFlatActor;
class UApplyComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// A nailpuller: applied to a nail it pulls it out; to a boarded window, it takes the boards off
UCLASS()
class HELLONEIGHBORREBORN_API ANailpuller : public AFlatActor
{
	GENERATED_BODY()

public:
	ANailpuller();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound ActionSound;   // 0x4D8

private:
	bool OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent);

};
