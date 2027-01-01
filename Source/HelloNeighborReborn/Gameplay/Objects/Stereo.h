// AStereo: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Stereo.generated.h"

class UActionComponent;
class UAudioComponent;
class UStaticMeshComponent;

// A stereo: switched on (used) it covers the noises within Radius and the Neighbor near it hears nothing
UCLASS()
class HELLONEIGHBORREBORN_API AStereo : public AElectric
{
	GENERATED_BODY()

public:
	AStereo();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Starts the music (the Neighbor hears it twice a second; nothing calls it in this build)
	void FillSound();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x4F0

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Radius;   // 0x500

	float m_fTimer;   // 0x504
	bool m_bPlaying;   // 0x508
	// The Neighbor switched it
	bool m_bBySosed;   // 0x509

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

};
