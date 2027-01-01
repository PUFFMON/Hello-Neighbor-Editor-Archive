#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Bell.generated.h"

class UApplyComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABell : public AFlatActor
{
	GENERATED_BODY()

public:
	ABell();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UApplyComponent* ApplyComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DeltaRotation;

private:
	bool OnApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent);
};