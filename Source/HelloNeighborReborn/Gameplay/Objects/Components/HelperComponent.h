// UHelperComponent: size 0x320 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "HelperComponent.generated.h"

// Saves the placement of an object into a slot (slot index)
DECLARE_MULTICAST_DELEGATE_OneParam(FHelperTransformSave, int32);
// Restores the placement of an object from a slot (slot index, instantly: without animations and sounds)
DECLARE_MULTICAST_DELEGATE_TwoParams(FHelperTransformSet, int32, bool);
// Whether an object is still at its saved placement (slot index, out: result; each handler sets it)
DECLARE_MULTICAST_DELEGATE_TwoParams(FHelperTransformCheck, int32, bool*);
// Saved games
DECLARE_MULTICAST_DELEGATE_OneParam(FHelperState, FArchive&);

// The hub through which the game saves, checks and restores the state of an actor
UCLASS()
class HELLONEIGHBORREBORN_API UHelperComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHelperComponent();

	// Saves the placement into the slot Index and the ones after it
	// Whether the object is as saved in a placement slot (the handlers of OnTransformCheck set the result)
	bool TransformPossible(int32 Index);
	void TransformSave(int32 Index);
	void TransformSet(int32 Index, bool bInstant);
	void ReadState(FArchive& Ar);
	void WriteState(FArchive& Ar);

	FHelperTransformSave OnTransformSave;   // 0xF0
	FHelperTransformSet OnTransformSet;   // 0x160
	FHelperTransformCheck OnTransformCheck;   // 0x1D0
	FHelperState OnReadState;   // 0x240
	FHelperState OnWriteState;   // 0x2B0
};
