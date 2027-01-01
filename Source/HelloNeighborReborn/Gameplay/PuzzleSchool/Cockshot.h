// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Cockshot.generated.h"

class USkeletalMeshComponent;

USTRUCT(BlueprintType)
struct FCockshotStay
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotStay")
	float Time;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotStay")
	float Percent;

	FCockshotStay()
	{
		Time = 0.0f;
		Percent = 0.0f;
	}
};

USTRUCT(BlueprintType)
struct FCockshotMoveData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotMoveData")
	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotMoveData")
	float ShowPercent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotMoveData")
	float HidePercent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotMoveData")
	int32 BackNumber;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CockshotMoveData")
	TArray<FCockshotStay> Stays;

	FCockshotMoveData()
	{
		Speed = 0.0f;
		ShowPercent = 0.0f;
		HidePercent = 0.0f;
		BackNumber = 0;
	}
};

enum ECockshotState
{
	CS_None,
	CS_Show,
	CS_Move,
	CS_Stay,
	CS_Leave,
	CS_Hide,
	CS_Die,
};

class ARifleButton;

/** A target of the shooting range. Comes up behind the counter, moves along and goes down again. */
UCLASS()
class HELLONEIGHBORREBORN_API ACockshot : public AElectric
{
	GENERATED_BODY()

public:
	ACockshot();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnTurnOn();
	void OnTurnOff();
	void OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cockshot")
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cockshot")
	float ShowTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cockshot")
	float HideTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cockshot")
	float DieTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cockshot")
	FCockshotMoveData MoveData;

	ECockshotState State;

	/** Back1Zone or Back2Zone of the button. */
	FBox Zone;

	/** How high the target is. */
	float Height;
	float Blend;
	float StayTime;
	int32 StayIndex;
	FVector FromLocation;
	FRotator FromRotation;
	ARifleButton* Button;

private:
	/** Place on the upper edge of the zone, 0 to 1 from one side to the other. */
	FVector GetPlace(float Percent) const;

	/** Returns true when it is there. */
	bool MoveTo(const FVector& Target, float DeltaSeconds);
};
