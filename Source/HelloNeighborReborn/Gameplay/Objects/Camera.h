// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Objects/Electric.h"
#include "Camera.generated.h"

class AActor;
class ACamtrol;
class AHuman;
class UMaterialInterface;
class UParticleSystemComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACamera : public AElectric
{
	GENERATED_BODY()

public:
	ACamera();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UParticleSystemComponent* SmokeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UMaterialInterface* MaterialOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	FSound Sound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void GuardDirection(const FVector& _direction);
	void GuardPoint(const FVector& targetPoint);
	void Reguard();
	void Unguard();
	void Crack();
	void SetAcceptable(bool _acceptable);

private:
	UPROPERTY(Transient)
	UMaterialInterface* MaterialOn;

	AHuman* pHuman;

public:
	enum E_STATE
	{
		ES_GUARDED,
		ES_UNGUARDED,
		ES_CRACKED,
	};

private:
	E_STATE state;
	FVector direction;
	float checkTime;
	bool detected;
	bool acceptable;
	void UpdateIndicator();
	void Prepare();
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
	void OnHit(AActor* pActor, const FVector& normalImpulse, const FHitResult& hit);
};
