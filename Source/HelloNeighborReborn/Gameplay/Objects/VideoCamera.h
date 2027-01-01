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

UCLASS()
class HELLONEIGHBORREBORN_API AVideoCamera : public AElectric
{
	GENERATED_BODY()

public:
	AVideoCamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void GoToInventory(AHuman* pHuman) override;

	void SetPoint(const FVector& Point);
	void Rehang();
	void UpdateState();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystemComponent* SmokeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* MaterialOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UScannerComponent* ScannerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float m_fIntervalSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 m_bRenderScanner : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* MaterialOn;

public:
	AHuman* m_pHuman;
	AActor* m_pHolderCamera;
	FVector m_vPoint;
	uint8 m_bBroken : 1;
	uint8 m_bTaken : 1;
	float m_fSoundTime;
	ECameraState m_eState;
	FVector m_vDirection;
	float m_fTimer;
	bool m_bSeeHuman;
	ECameraState m_eSavedState[2];
	FVector m_vSavedDirection[2];

	uint8 Pad_574[0xC];

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);

protected:

private:
	UFUNCTION()
	void OnSeePawn(APawn* pOtherPawn);
};
