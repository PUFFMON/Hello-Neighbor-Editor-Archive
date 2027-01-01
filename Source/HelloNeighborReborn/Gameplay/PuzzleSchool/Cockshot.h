// ACockshot: size 0x560 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Cockshot.generated.h"

class ARifleButton;
class USkeletalMeshComponent;

// A shooting range target: enabled it rises (ShowTime) in the back zone of its button (MoveData.BackNumber) at
// ShowPercent of its length, moves to each stay (at MoveData.Speed) and waits there, moves to HidePercent and sinks
// (HideTime); hit by a bullet it switches off and scores
UCLASS()
class HELLONEIGHBORREBORN_API ACockshot : public AElectric
{
	GENERATED_BODY()

public:
	ACockshot();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Starts the target (when idle)
	void Enable();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShowTime;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HideTime;   // 0x4E4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DieTime;   // 0x4E8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FCockshotMoveData MoveData;   // 0x4F0

	// 0 idle, 1 rising, 2 moving to a stay, 3 staying, 4 moving to the hide point, 5 sinking, 6 falling (shot down)
	int32 m_nState;   // 0x510
	// The back zone it moves in
	FBox m_Box;   // 0x514
	// Its own height (bounds)
	float m_fHeight;   // 0x530
	// Of the rise, sink and fall
	float m_fProgress;   // 0x534
	// At a stay
	float m_fTimer;   // 0x538
	int32 m_nStay;   // 0x53C
	// Where the rise or the sink started; the rotation the fall started at
	FVector m_vStartLocation;   // 0x540
	FRotator m_rStartRotation;   // 0x54C
	// The button the target is connected to
	ARifleButton* pButton;   // 0x558

private:
	// A point of the zone along its length (X), in its middle (Y), on its top (Z)
	FVector GetMovePoint(float Percent)
	{
		return FVector(FMath::Lerp(m_Box.Min.X, m_Box.Max.X, Percent), m_Box.GetCenter().Y, m_Box.Max.Z);
	}

	void OnHit(AActor* pOther, const FVector& NormalImpulse, const FHitResult& Hit);
};
