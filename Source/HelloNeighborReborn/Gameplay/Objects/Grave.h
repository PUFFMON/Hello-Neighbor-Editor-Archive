// AGrave: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Grave.generated.h"

class AMechanic;
class UBoxComponent;
class UStaticMeshComponent;

// A grave: the shovel digs its soil down (4 times), a bell placed on its action box powers LinkMechanic
UCLASS()
class HELLONEIGHBORREBORN_API AGrave : public AFlatActor
{
	GENERATED_BODY()

public:
	AGrave();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// One dig: the soil goes 15 units down, the last (4th) time 140
	void SoilDown();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* ActionBox;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Soil;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AMechanic* LinkMechanic;   // 0x4E0

	// The digs so far
	int32 m_nDigs;   // 0x4E8
};