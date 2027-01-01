// AVideoCamera: size 0x580 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Gameplay/Objects/Camera.h"
#include "VideoCamera.generated.h"

class AHuman;
class APawn;
class UMaterialInterface;
class UParticleSystemComponent;
class UScannerComponent;
class UStaticMeshComponent;

// The Neighbor's video camera: hung on a holder (SetPoint) and powered, its scanner sees the player and it rings
// (Sound every m_fIntervalSound seconds, the Neighbor hears every sight at the player); a physics object knocks it
// down (broken: it smokes while powered)
UCLASS()
class HELLONEIGHBORREBORN_API AVideoCamera : public AElectric
{
	GENERATED_BODY()

public:
	AVideoCamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void GoToInventory(AHuman* pHuman) override;

	// Hangs the camera looking at a point (switched on)
	void SetPoint(const FVector& Point);
	// Hangs the camera as it is (switched on)
	void Rehang();
	// The smoke (while broken and powered)
	void UpdateState();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystemComponent* SmokeComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* MaterialOff;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UScannerComponent* ScannerComponent;   // 0x4F8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fIntervalSound;   // 0x510

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 m_bRenderScanner : 1;   // 0x514 mask 0x1

public:
	AHuman* m_pHuman;   // 0x518
	// The holder the Neighbor hung the camera on (UBehSetCamera)
	AActor* m_pHolderCamera;   // 0x520
	// The point the camera looks at
	FVector m_vPoint;   // 0x528
	// Knocked down by a physics object (the Neighbor hangs it again when he checks it); taken by the player
	uint8 m_bBroken : 1;   // 0x534 mask 0x1
	uint8 m_bTaken : 1;   // 0x534 mask 0x2
	// Until the next ring
	float m_fSoundTime;   // 0x538
	ECameraState m_eState;   // 0x53C
	// Saved in the placement slots with the state (not set by this version)
	FVector m_vDirection;   // 0x540
	// Not used by this version
	float m_fTimer;   // 0x54C
	bool m_bSeeHuman;   // 0x550
	ECameraState m_eSavedState[2];   // 0x554
	FVector m_vSavedDirection[2];   // 0x55C

	// 0x574 - 0x580: padding
	uint8 Pad_574[0xC];

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	// Placement slots and saved games, bound to the helper component
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);


protected:
	// It was knocked down or taken: the blueprint
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void OnChangeCamera();   // flags 0x08080800, parms 0x0

private:
	// The scanner sees the player
	UFUNCTION()
	void OnSeePawn(APawn* pOtherPawn);   // flags 0x00040401, parms 0x8
};
