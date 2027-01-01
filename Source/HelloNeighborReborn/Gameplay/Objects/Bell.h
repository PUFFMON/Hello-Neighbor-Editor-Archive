// ABell: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bell.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

// Placed on a grave (used on its action box): stays there (at DeltaLocation/DeltaRotation from the grave) and powers the
// grave's mechanic
UCLASS()
class HELLONEIGHBORREBORN_API ABell : public AFlatActor
{
	GENERATED_BODY()

public:
	ABell();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRotation;   // 0x4E4

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};