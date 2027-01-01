// ATV: size 0x560 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Tumbler.h"
#include "TV.generated.h"

class UAnimationAsset;
class UAudioComponent;

// A TV: plays its sound while on with electricity; switched on by the player, the Neighbor hears it twice a second
// until he has looked at it
UCLASS()
class HELLONEIGHBORREBORN_API ATV : public ATumbler
{
	GENERATED_BODY()

public:
	ATV();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void ChangeConnection() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* AudioComponent;   // 0x518

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;   // 0x520

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimOnOff;   // 0x530

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSit;   // 0x538

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimRandom1;   // 0x540

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimRandom2;   // 0x548

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimRandom3;   // 0x550

	// Time to the next noise the Neighbor hears
	float m_fTimer;   // 0x558

};
