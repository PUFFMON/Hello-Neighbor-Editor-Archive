// ACrow: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Crow.generated.h"

class AHuman;
class UStaticMeshComponent;

// A crow: caws (SeeSound, the Neighbor hears it at the player) when the player has it on screen; checks twice a second,
// then rests 3 seconds
UCLASS()
class HELLONEIGHBORREBORN_API ACrow : public AFlatActor
{
	GENERATED_BODY()

public:
	ACrow();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound SeeSound;   // 0x4D0

	AHuman* m_pHuman;   // 0x4E0
	float m_fTimer;   // 0x4E8

};
