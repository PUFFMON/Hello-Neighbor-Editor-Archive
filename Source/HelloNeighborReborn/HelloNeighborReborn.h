// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Engine.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"

// Collision channels, named in Config/DefaultEngine.ini
#define ECC_Sosed ECC_GameTraceChannel1
#define ECC_Flat ECC_GameTraceChannel2
#define ECC_Human ECC_GameTraceChannel3

/** First actor of this class that is part of a running level, or nullptr. */
template<class T>
T* FindFirstActor()
{
	for (TObjectIterator<T> It; It; ++It)
	{
		if (It->IsActorInitialized() && !It->IsPendingKill())
		{
			return *It;
		}
	}
	return nullptr;
}
