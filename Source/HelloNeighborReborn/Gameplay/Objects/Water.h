// AWater: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Water.generated.h"

class AFlatActor;
class APhysicsVolume;
class UMaterialInterface;
class UStaticMeshComponent;

// A water (a cube): liquid (overlapped by physics objects: their water components react), ice (blocking: the objects
// in it are held) or none; the physics volume at its center (the player swims) is enabled with it
UCLASS()
class HELLONEIGHBORREBORN_API AWater : public AElectric
{
	GENERATED_BODY()

public:
	AWater();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

	void SetMode(EWaterMode NewMode);

	UPROPERTY(BlueprintReadOnly)
	UStaticMeshComponent* CubeComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* IceMaterial;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* WaterMaterial;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EWaterMode Mode;   // 0x4F0

	// The physics objects in the water
	TArray<AFlatActor*> m_Objects;   // 0x4F8
	APhysicsVolume* pPhysicsVolume;   // 0x508
	// The objects already in the water at the start were found (the first Tick)
	bool m_bTicked;   // 0x510


private:
	// Bound to the game mode: the level is restored
	void Refresh();
};
