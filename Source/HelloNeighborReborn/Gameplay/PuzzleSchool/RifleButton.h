// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/PuzzleSchool/Cockshot.h"
#include "RifleButton.generated.h"

class ACockshot;
class AFlatActor;
class ARifleScoreboard;
class UBoxComponent;

USTRUCT(BlueprintType)
struct FRoundSpawn
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoundSpawn")
	float PauseTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoundSpawn")
	FCockshotMoveData MoveData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoundSpawn")
	TSubclassOf<class ACockshot> CockshotClass;

	FRoundSpawn()
	{
		PauseTime = 0.0f;
	}
};

USTRUCT(BlueprintType)
struct FRoundData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoundData")
	TArray<FRoundSpawn> Spawns;

	FRoundData()
	{
	}
};

USTRUCT(BlueprintType)
struct FRoundAward
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoundAward")
	int32 MinScore;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoundAward")
	TSubclassOf<class AFlatActor> AwardClass;

	FRoundAward()
	{
		MinScore = 0;
	}
};

enum ERifleButtonState
{
	RBS_Idle,
	RBS_Pause,
	RBS_Spawn,
};

/** Starts the game at the shooting range: lets the targets appear and hands out the award. */
UCLASS()
class HELLONEIGHBORREBORN_API ARifleButton : public ASwitcher
{
	GENERATED_BODY()

public:
	ARifleButton();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnTurnOn();
	void OnTurnOff();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleButton")
	UBoxComponent* Back1Zone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleButton")
	UBoxComponent* Back2Zone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleButton")
	TArray<FRoundAward> Awards;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleButton")
	TArray<FRoundData> Rounds;

	ERifleButtonState State;
	float Time;
	int32 SpawnIndex;

	/** Like SpawnIndex for the next round, the original never sets it back to 0. */
	int32 Round;

	/** Targets of this round. */
	TArray<ACockshot*> Cockshots;
	ARifleScoreboard* Scoreboard;

private:
	/** The best one for the score comes out of the tube. */
	void GiveAward();
};
