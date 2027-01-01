#pragma once

#include "Gameplay/Objects/Tumbler.h"
#include "TV.generated.h"

class UAnimationAsset;
class UAudioComponent;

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
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimOnOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimSit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimRandom1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimRandom2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimRandom3;

	float m_fTimer;
};
