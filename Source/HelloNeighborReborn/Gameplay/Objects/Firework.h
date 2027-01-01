#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Firework.generated.h"

class UActionComponent;
class UAudioComponent;
class UParticleSystem;
class UParticleSystemComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AFirework : public AFlatActor
{
	GENERATED_BODY()

public:
	AFirework();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DelayTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StunTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Radius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystem* Explode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystem* Sparks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound PrepareSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound ExplodeSound;

	float m_fTime;
	bool m_bBySosed;
	UParticleSystemComponent* m_pSparks;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
	static bool CheckHide(AActor* pActor);
};
