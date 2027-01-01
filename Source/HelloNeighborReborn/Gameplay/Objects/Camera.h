// ACamera: size 0x550 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Camera.generated.h"

class UMaterialInterface;
class UParticleSystemComponent;
class UStaticMeshComponent;
class AHuman;

// The state of a camera (saved in the placement slots and games as int32)
enum ECameraState
{
	// hung on a wall, looking along its direction
	CS_Hung,
	CS_Idle,
	// hit by a physics object: smokes while powered
	CS_Broken,
};

// A security camera: hung (Hang) and powered (its camtrol), it watches for the player along its direction and rings
// (Sound, the Neighbor hears it at the player) when it starts seeing the player
UCLASS()
class HELLONEIGHBORREBORN_API ACamera : public AElectric
{
	GENERATED_BODY()

public:
	ACamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Hangs the camera looking along a direction (slightly down)
	void Hang(const FVector& Direction);
	// Hangs the camera looking at a point
	void HangTo(const FVector& Point);
	// The material (on while hung and powered) and the smoke (while broken and powered)
	void UpdateState();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystemComponent* SmokeComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* MaterialOff;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x4F0

private:
	UPROPERTY(Transient)
	UMaterialInterface* MaterialOn;   // 0x500

public:
	AHuman* m_pHuman;   // 0x508
	ECameraState m_eState;   // 0x510
	FVector m_vDirection;   // 0x514
	float m_fTimer;   // 0x520
	bool m_bSeeHuman;   // 0x524
	// The camtrol has electricity
	bool m_bPowered;   // 0x525
	ECameraState m_eSavedState[2];   // 0x528
	FVector m_vSavedDirection[2];   // 0x530

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

};
