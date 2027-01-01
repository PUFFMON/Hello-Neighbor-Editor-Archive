// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "ScannerComponent.generated.h"

class AActor;
class AController;
class APawn;

UCLASS(ClassGroup = (Custom), hidecategories = (Trigger, PhysicsVolume), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UScannerComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UScannerComponent();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSeePawnDelegate, APawn*, Pawn);
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	float GetPeripheralVisionCosine() const { return PeripheralVisionCosine; }
	bool IsVisibleActor(const AActor* pActor) const;

	// Maximum sight distance.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SCANNER")
	float SightRadius;

	// Amount of time between pawn sensing updates. Use SetSensingInterval() to adjust this at runtime. A value <= 0 prevents any updates.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SCANNER")
	float SensingInterval;

	// How far to the side AI can see, in degrees. Use SetPeripheralVisionAngle to change the value at runtime.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SCANNER")
	float PeripheralVisionAngle;

	// Delegate to execute when we see a Pawn.
	UPROPERTY(BlueprintAssignable)
	FSeePawnDelegate OnSeePawn;


private:
	void CheckPawn();
	bool IsSeePoint(const FVector& vPos, bool bMaySkipChecks) const;
	AController* GetSensorController() const;
	bool HasLineOfSightTo(const AActor* Other) const;
	float m_fTimer;
	float PeripheralVisionCosine;
};
