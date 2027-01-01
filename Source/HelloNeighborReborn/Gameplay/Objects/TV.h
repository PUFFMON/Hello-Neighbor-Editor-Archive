// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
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
	virtual void Tick(float DeltaTime) override;
	virtual void ChangeConnection() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	UAudioComponent* AudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TV")
	FSound Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimOnOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimSit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimRandom1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimRandom2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ActorAnimation")
	UAnimationAsset* AnimRandom3;


private:
	float m_fNotifyTimer;
};
