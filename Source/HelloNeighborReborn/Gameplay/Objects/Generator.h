#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Generator.generated.h"

class UAudioComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AGenerator : public AElectric
{
	GENERATED_BODY()

public:
	AGenerator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void FillSound();
	void EmptySound();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound LoopSound;

	float m_fTimer;
	bool m_bPlaying;
};
