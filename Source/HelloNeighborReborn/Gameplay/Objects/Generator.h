// AGenerator: size 0x500 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Generator.generated.h"

class UAudioComponent;
class UStaticMeshComponent;

// A generator (static); its loop sound starts with FillSound (nothing calls it in this build)
UCLASS()
class HELLONEIGHBORREBORN_API AGenerator : public AElectric
{
	GENERATED_BODY()

public:
	AGenerator();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Starts or stops the loop sound (nothing calls them in this build)
	void FillSound();
	void EmptySound();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound LoopSound;   // 0x4E8

	float m_fTimer;   // 0x4F8
	bool m_bPlaying;   // 0x4FC

};
