// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "Stereo.generated.h"

class AActor;
class UAudioComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AStereo : public AElectric
{
	GENERATED_BODY()

public:
	AStereo();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stereo")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stereo")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stereo")
	FSound Sound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stereo")
	float Radius;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float soundNotifyTimer;
	bool switched;
	bool switchBySosed;
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
	void ElectricityOn();
	void ElectricityOff();
};
