// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Components/ActorComponent.h"
#include "HelperComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnStateSave, int32);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnStateLoad, int32, bool);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnStateCompare, int32, bool&);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnStateSerialize, FArchive&);

UCLASS()
class HELLONEIGHBORREBORN_API UHelperComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHelperComponent();

	// An item remembers two states: slot 0 is how it was placed, slot 1 is free for the game.

	/** Remember the current state in this slot. */
	FOnStateSave OnSaveState;

	/** Go back to the state in this slot. */
	FOnStateLoad OnLoadState;

	/** Is the item still in the state of this slot? */
	FOnStateCompare OnCompareState;

	/** Read from a save file. */
	FOnStateSerialize OnLoadGame;

	/** Write to a save file. */
	FOnStateSerialize OnSaveGame;

	void SaveState(int32 Slot);
};
