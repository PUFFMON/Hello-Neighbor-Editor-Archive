// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Firework.generated.h"

class AActor;
class UAudioComponent;
class UParticleSystem;
class UParticleSystemComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFirework : public AFlatActor
{
	GENERATED_BODY()

public:
	AFirework();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	float DelayTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	float StunTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	float Radius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	UParticleSystem* Explode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	UParticleSystem* Sparks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	FSound PrepareSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firework")
	FSound ExplodeSound;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float timer;
	bool fireBySosed;

	UParticleSystemComponent* pSparksComponent;

	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
};
