// The template functions of UFlatStatics (FindNearest)

#pragma once

#include "Framework/FlatStatics.h"
#include "Gameplay/LogicVolume.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

template<class T>
T* UFlatStatics::FindNearest(const FString& Tag, const FVector& Location, const TArray<T*>* pIgnore)
{
	T* pNearest = nullptr;
	float fNearest = 0.0f;
	TArray<FString> Tags;
	if (!Tag.IsEmpty())
	{
		Tags.Add(Tag);
	}
	for (TGameObjectIterator<T> It; It; ++It)
	{
		// on the level: not a held or deleted physics object, not hidden
		if (It->IsActorInitialized() && (It->FlatComponent->Type != EFlatType::FT_Physic ||
			((It->FlatComponent->Mode == EFlatMode::FM_Free || It->FlatComponent->Mode == EFlatMode::FM_Fixed || It->FlatComponent->Mode == EFlatMode::FM_Suspend) &&
			!ALogicVolume::Check(EVolumeType::VT_NoVisible, *It))))
		{
			bool bTag = false;
			if (Tags.Num() < 1)
			{
				bTag = true;
			}
			else
			{
				for (int32 i = 0; i < Tags.Num(); i++)
				{
					if (It->ActorHasTag(FName(*Tags[i])))
					{
						bTag = true;
						break;
					}
				}
			}
			bool bNotIgnored = !pIgnore || pIgnore->Find(*It) < 0;
			if (bTag && bNotIgnored)
			{
				float fDistance = CalcDistance(Location, It->GetActorLocation());
				if (!pNearest || fDistance < fNearest)
				{
					pNearest = *It;
					fNearest = fDistance;
				}
			}
		}
	}
	return pNearest;
}

template<class T>
T* UFlatStatics::FindNearest(const FString& Tag, const FVector& Location, T* pIgnore)
{
	TArray<T*> Ignore;
	if (pIgnore)
	{
		Ignore.Add(pIgnore);
	}
	return FindNearest<T>(Tag, Location, &Ignore);
}

template<class T>
T* UFlatStatics::FindNearest(const FString& Tag, AActor* pActor, T* pIgnore)
{
	TArray<T*> Ignore;
	if (pIgnore)
	{
		Ignore.Add(pIgnore);
	}
	if (pActor)
	{
		return FindNearest<T>(Tag, pActor->GetActorLocation(), &Ignore);
	}
	return nullptr;
}

