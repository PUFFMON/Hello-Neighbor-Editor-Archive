// AParrot: size 0x560 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Parrot.generated.h"

class AHuman;
class UAudioComponent;
class USkeletalMeshComponent;
class UStaticMeshComponent;

// The Neighbor's parrot: idle (random idle animations); while the player is in its room it watches him, turning to
// face him, and when it is out of his sight for half a second it croaks (NotSeeSound, 2, 3; the Neighbor hears the
// player)
UCLASS()
class HELLONEIGHBORREBORN_API AParrot : public AFlatActor
{
	GENERATED_BODY()

public:
	AParrot();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound NotSeeSound;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound NotSeeSound2;   // 0x4F0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound NotSeeSound3;   // 0x500

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FParrotAnimations Animations;   // 0x510

	// 0: idle, 1: watching the player
	int32 m_nState;   // 0x540
	AHuman* m_pHuman;   // 0x548
	// Out of the player's sight (negative: the pause after a croak)
	float m_fTimer;   // 0x550
	// Until the next room check (every 0.3 seconds)
	float m_fRoomTime;   // 0x554
	// The player is in the parrot's room
	bool m_bSameRoom;   // 0x558
	// Croaks since the player last saw it
	int32 m_nCroaks;   // 0x55C

private:
	// One of the three random idle animations
	void PlayRandIdle();
};
