// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Electric.h"
#include "VideoCamera.generated.h"

class AActor;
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
	virtual void Tick(float DeltaTime) override;
	virtual void Load(const FJsonObject* pJsonObject) override;
	virtual void Save(FJsonObject* pJsonObject) const override;
	const FVector& GetObservationPoint() const { return m_vObservationPoint; }
	void SetObservationPoint(const FVector& vPoint);

	UFUNCTION(BlueprintPure, Category = "VideoCamera", meta = (DisplayName = "IsBroken"))
	bool IsBroken() const { return m_bBroken; }

	void SetBroken(bool bBroken);

	UFUNCTION(BlueprintPure, Category = "VideoCamera", meta = (DisplayName = "IsGrab"))
	bool IsGrab() const { return m_bGrab; }

	virtual void Grab(AActor* pGrabObject) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void CreateHolderCamera(AActor*& HolderCamera);

	void SetHolder(AActor* pHolder);

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor", meta = (DisplayName = "OnChangeCamera"))
	void OnChangeCamera();


private:
	UFUNCTION()
	void OnSeePawn(APawn* pOtherPawn);

	void OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera")
	UParticleSystemComponent* SmokeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera")
	UMaterialInterface* MaterialOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera", meta = (DisplayName = "Scanner Component"))
	UScannerComponent* ScannerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera")
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera", meta = (DisplayName = "IntervalSound"))
	float m_fIntervalSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VideoCamera", meta = (DisplayName = "RenderScanner"))
	uint8 m_bRenderScanner:1;


private:
	AHuman* m_pHuman;
	AActor* m_pHolder;
	FVector m_vObservationPoint;
	bool m_bBroken;
	bool m_bGrab;
	float m_fTimerIntervalSound;
};
