#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "RifleTube.generated.h"

class UAnimationAsset;
class UBoxComponent;
class USkeletalMeshComponent;

struct FTubeObject
{
	int32 nState;
	FVector vScale;
	AFlatActor* pActor;
	float fTime;
};

struct FTubeAward
{
	int32 nState;
	AFlatActor* pActor;
	float fTime;
};

UCLASS()
class HELLONEIGHBORREBORN_API ARifleTube : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifleTube();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void GiveAward(UClass* AwardClass);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* DangerZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* OutZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* InZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimationReturn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimationAward;

	TArray<FTubeObject> m_Objects;
	TArray<FTubeAward> m_Awards;
	float m_fCheckTime;
};
