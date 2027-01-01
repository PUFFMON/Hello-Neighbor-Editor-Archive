// UScannerComponent: size 0x240 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "ScannerComponent.generated.h"

class AFlatActor;
class APawn;

// A sight sensor made after the engine's pawn sensing: every SensingInterval seconds it looks for the player within
// SightRadius and PeripheralVisionAngle of the component and broadcasts OnSeePawn when nothing is in the way
UCLASS()
class HELLONEIGHBORREBORN_API UScannerComponent : public USceneComponent
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSeePawnDelegate, APawn*, Pawn);   // flags 0x00130000, parms 0x8

public:
	UScannerComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Whether the object is in sight (a bulb or a flashlight on also when one of its points is)
	bool IsVisibleActor(AActor* pActor);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SightRadius;   // 0x210

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SensingInterval;   // 0x214

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PeripheralVisionAngle;   // 0x218

	UPROPERTY(BlueprintAssignable)
	FSeePawnDelegate OnSeePawn;   // 0x220

	// Since the last look
	float m_fTimer;   // 0x230
	// The cosine of PeripheralVisionAngle
	float m_fPeripheralVisionCosine;   // 0x234

private:
	// Looks for the player: OnSeePawn when seen
	void CheckHuman();
	// Within SightRadius and PeripheralVisionAngle of the component (bMaySkipChecks: the farther, the likelier missed)
	bool IsPointInSight(const FVector& Location, bool bMaySkipChecks);
	// Nothing in the way from the component to the actor; a bulb or a flashlight on also to one of its points, the player
	// also to his body or his legs
	bool HasLineOfSightTo(AActor* Other);
};
