// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/Electric.h"
#include "Camera.generated.h"

class AHuman;
class UMaterialInterface;
class UParticleSystemComponent;
class UStaticMeshComponent;

enum ECameraState
{
	CS_Active,
	CS_NotPlaced,
	CS_Broken,
};

/** Camera that tells the neighbour when it sees the player. */
UCLASS()
class HELLONEIGHBORREBORN_API ACamera : public AElectric
{
	GENERATED_BODY()

public:
	ACamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Fixes the camera where it is and switches it on. */
	void Place(const FVector& NewDirection);

	/** Shows the "on" or "off" material. */
	void UpdateMaterial();

	void OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit);

	void SaveCameraState(int32 Slot);
	void LoadCameraState(int32 Slot, bool bReset);
	void CompareCameraState(int32 Slot, bool& bSame);
	void SerializeCamera(FArchive& Ar);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UParticleSystemComponent* SmokeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UMaterialInterface* MaterialOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	FSound Sound;

	UPROPERTY(Transient)
	UMaterialInterface* MaterialOn;

	AHuman* Human;
	ECameraState State;
	/** Where it looks. */
	FVector Direction;
	/** Time since the last look for the player. */
	float LookTime;
	bool bSeesHuman;

	/** The camera monitor (ACamtrol) is on. */
	bool bCamtrolOn;

	/** The two remembered states, see UHelperComponent. */
	int32 SavedState[2];
	FVector SavedDirection[2];
};
