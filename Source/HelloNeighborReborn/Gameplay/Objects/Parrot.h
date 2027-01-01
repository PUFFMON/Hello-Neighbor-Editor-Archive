#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Parrot.generated.h"

class AHuman;
class UAudioComponent;
class USkeletalMeshComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AParrot : public AFlatActor
{
	GENERATED_BODY()

public:
	AParrot();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound NotSeeSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound NotSeeSound2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound NotSeeSound3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FParrotAnimations Animations;

	int32 m_nState;
	AHuman* m_pHuman;
	float m_fTimer;
	float m_fRoomTime;
	bool m_bSameRoom;
	int32 m_nCroaks;

private:
	void PlayRandIdle();
};
