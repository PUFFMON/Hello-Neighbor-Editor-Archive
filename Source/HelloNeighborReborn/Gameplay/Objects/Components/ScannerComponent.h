#pragma once

#include "HNTypes.h"
#include "ScannerComponent.generated.h"

class AFlatActor;
class APawn;

UCLASS()
class HELLONEIGHBORREBORN_API UScannerComponent : public USceneComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSeePawnDelegate, APawn*, Pawn);

public:
	UScannerComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool IsVisibleActor(AActor* pActor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SightRadius;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SensingInterval;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PeripheralVisionAngle;

	UPROPERTY(BlueprintAssignable)
	FSeePawnDelegate OnSeePawn;

	float m_fTimer;
	float m_fPeripheralVisionCosine;

private:
	void CheckHuman();
	bool IsPointInSight(const FVector& Location, bool bMaySkipChecks);
	bool HasLineOfSightTo(AActor* Other);
};
