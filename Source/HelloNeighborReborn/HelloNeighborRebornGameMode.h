// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/GameMode.h"
#include "HelloNeighborRebornGameMode.generated.h"

class AHuman;

DECLARE_MULTICAST_DELEGATE(FOnResetRound);

UCLASS()
class HELLONEIGHBORREBORN_API AHelloNeighborRebornGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	AHelloNeighborRebornGameMode();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** The player went to bed or was caught: next round, or a dream. */
	void NextRound();

	/** Writes every item that is not put back between rounds (Restore = FR_Never) to a file. */
	void SaveGame(const FString& Filename);

	/** Saved/save.dat. */
	static FString GetSaveFilename();

	/** Read in the first frame of the level, then empty again. */
	static FString PendingLoad;

	/** Sent when a new round starts. The player and all items put themselves back. */
	FOnResetRound OnResetRound;

	/** The player of this level. */
	AHuman* Human;

	/** Number of dreams the player had (0 to 2). */
	int32 DreamState;

	/** Rounds since the start or the last dream. */
	int32 RoundCount;

	/** Seconds since the start or the last dream. Starts at -60. */
	float Time;

	/** Does the next round start by itself when the player was caught? Not in the dream with the neighbour. */
	bool bCanAutoRound;

private:
	void LoadGame(const FString& Filename);

	/** Starts the first scenario with this DreamIndex. */
	void StartDream(int32 DreamIndex);
};
