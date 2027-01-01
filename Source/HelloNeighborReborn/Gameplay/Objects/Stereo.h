#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Stereo.generated.h"

class UActionComponent;
class UAudioComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AStereo : public AElectric
{
	GENERATED_BODY()

public:
	AStereo();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void FillSound();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Radius;

	float m_fTimer;
	bool m_bPlaying;
	bool m_bBySosed;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
