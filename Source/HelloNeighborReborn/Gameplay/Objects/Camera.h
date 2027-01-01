#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Camera.generated.h"

class UMaterialInterface;
class UParticleSystemComponent;
class UStaticMeshComponent;
class AHuman;

enum ECameraState
{
	CS_Hung,
	CS_Idle,
	CS_Broken,
};

UCLASS()
class HELLONEIGHBORREBORN_API ACamera : public AElectric
{
	GENERATED_BODY()

public:
	ACamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void Hang(const FVector& Direction);
	void HangTo(const FVector& Point);
	void UpdateState();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystemComponent* SmokeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* MaterialOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

private:
	UPROPERTY(Transient)
	UMaterialInterface* MaterialOn;

public:
	AHuman* m_pHuman;
	ECameraState m_eState;
	FVector m_vDirection;
	float m_fTimer;
	bool m_bSeeHuman;
	bool m_bPowered;
	bool m_bForcePower = false;
	ECameraState m_eSavedState[2];
	FVector m_vSavedDirection[2];

private:
	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);
	void OnTransformCheck(int32 Index, bool* pResult);
	void OnTransformSave(int32 Index);
	void OnTransformSet(int32 Index, bool bInstant);
	void OnWriteState(FArchive& Ar);
	void OnReadState(FArchive& Ar);
};
