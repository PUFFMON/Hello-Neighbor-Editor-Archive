// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "Generator.generated.h"

class UAudioComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AGenerator : public AElectric
{
	GENERATED_BODY()

public:
	AGenerator();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator")
	FSound LoopSound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float timer;
	bool working;
	void ElectricityOn();
	void ElectricityOff();
};
