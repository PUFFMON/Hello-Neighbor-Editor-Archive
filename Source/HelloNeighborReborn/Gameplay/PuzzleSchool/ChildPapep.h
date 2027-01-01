// AChildPapep: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "ChildPapep.generated.h"

class UStaticMeshComponent;

// A child's paper object (a paper plane when bAircraft: thrown fast enough and not spinning it glides, its vertical
// speed held to 17; otherwise its speeds are held to 200 and its spin to 90 per axis)
UCLASS()
class HELLONEIGHBORREBORN_API AChildPapep : public AFlatActor
{
	GENERATED_BODY()

public:
	AChildPapep();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bAircraft;   // 0x4D0 mask 0xFF


};
