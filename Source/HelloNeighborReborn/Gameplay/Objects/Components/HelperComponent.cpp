#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

UHelperComponent::UHelperComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
}

bool UHelperComponent::TransformPossible(int32 Index)
{
	bool bResult = true;
	OnTransformCheck.Broadcast(Index, &bResult);
	return bResult;
}

void UHelperComponent::TransformSave(int32 Index)
{
	for (; Index < 2; Index++)
	{
		OnTransformSave.Broadcast(Index);
	}
}

void UHelperComponent::TransformSet(int32 Index, bool bInstant)
{
	OnTransformSet.Broadcast(Index, bInstant);
}

void UHelperComponent::ReadState(FArchive& Ar)
{
	OnReadState.Broadcast(Ar);
}

void UHelperComponent::WriteState(FArchive& Ar)
{
	OnWriteState.Broadcast(Ar);
}
