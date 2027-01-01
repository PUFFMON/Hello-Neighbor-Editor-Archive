// ARifleTube: size 0x520 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "RifleTube.generated.h"

class UAnimationAsset;
class UBoxComponent;
class USkeletalMeshComponent;

// An object the tube takes back (size 0x20)
struct FTubeObject
{
	// 0: moving into the in zone, 1: shrinking, 2: waiting (the return animation), 3: growing back in the out zone
	int32 nState;   // 0x0
	// Its scale before it shrank
	FVector vScale;   // 0x4
	AFlatActor* pActor;   // 0x10
	float fTime;   // 0x18
};

// An award the tube gives out (size 0x18)
struct FTubeAward
{
	// 0: waiting (the award animation), 1: growing
	int32 nState;   // 0x0
	AFlatActor* pActor;   // 0x8
	float fTime;   // 0x10
};

// The shooting range tube: every half second it takes the free physic objects of its danger zone (no bullets),
// pulls them into the in zone, shrinks them and gives them back grown in the out zone; GiveAward spawns an award in
// the out zone growing from nothing
UCLASS()
class HELLONEIGHBORREBORN_API ARifleTube : public AFlatActor
{
	GENERATED_BODY()

public:
	ARifleTube();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Spawns an award of the class in the out zone
	void GiveAward(UClass* AwardClass);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* DangerZoneBox;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* OutZoneBox;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* InZoneBox;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimationReturn;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimationAsset* AnimationAward;   // 0x4F0

	TArray<FTubeObject> m_Objects;   // 0x4F8
	TArray<FTubeAward> m_Awards;   // 0x508
	// Until the next danger zone check
	float m_fCheckTime;   // 0x518

};
