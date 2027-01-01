#pragma once

#include "HNTypes.h"
#include "HelperComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FHelperTransformSave, int32);
DECLARE_MULTICAST_DELEGATE_TwoParams(FHelperTransformSet, int32, bool);
DECLARE_MULTICAST_DELEGATE_TwoParams(FHelperTransformCheck, int32, bool*);
DECLARE_MULTICAST_DELEGATE_OneParam(FHelperState, FArchive&);

UCLASS()
class HELLONEIGHBORREBORN_API UHelperComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHelperComponent();

	bool TransformPossible(int32 Index);
	void TransformSave(int32 Index);
	void TransformSet(int32 Index, bool bInstant);
	void ReadState(FArchive& Ar);
	void WriteState(FArchive& Ar);

	FHelperTransformSave OnTransformSave;
	FHelperTransformSet OnTransformSet;
	FHelperTransformCheck OnTransformCheck;
	FHelperState OnReadState;
	FHelperState OnWriteState;
};
