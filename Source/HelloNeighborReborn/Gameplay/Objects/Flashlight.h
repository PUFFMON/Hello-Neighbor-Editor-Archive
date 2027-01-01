// AFlashlight: size 0x540 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Tumbler.h"
#include "Flashlight.generated.h"

class UInteractiveComponent;
class USpotLightComponent;

// A flashlight: switched on the blueprint lights its spot light (off at first); while on, points along its beam are
// kept up to date (to what it hits, at most its reach)
UCLASS()
class HELLONEIGHBORREBORN_API AFlashlight : public ATumbler
{
	GENERATED_BODY()

public:
	AFlashlight();

	virtual void Tick(float DeltaSeconds) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpotLightComponent* SpotlightComponent;   // 0x520

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x528

public:
	// The points along the beam
	TArray<FVector> m_Points;   // 0x530

private:
	void OnInteractChanged(AActor* pActor);

};