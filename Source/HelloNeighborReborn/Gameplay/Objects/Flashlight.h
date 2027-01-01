// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Tumbler.h"
#include "Flashlight.generated.h"

class AActor;
class UInteractiveComponent;
class USpotComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFlashlight : public ATumbler
{
	GENERATED_BODY()

public:
	AFlashlight();
	virtual void Tick(float DeltaTime) override;
	const TArray<FVector>& GetLightPoint() const { return m_LightPoint; }

private:
	void OnInteractChange(AActor* pInteractMaker);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	USpotComponent* SpotComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	UInteractiveComponent* InteractiveComponent;


private:
	TArray<FVector> m_LightPoint;
};
