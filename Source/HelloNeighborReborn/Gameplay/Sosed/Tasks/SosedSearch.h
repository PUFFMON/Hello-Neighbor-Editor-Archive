// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Sosed/Point.h"

class ACaller;
class ADoor;
class AElevator;
class AFlatActor;
class AOutDoors;
class ASosed;

/** How the neighbour finds his way around the level. */
namespace SosedSearch
{
	/** Every actor of this class in the running level. */
	template<class T>
	TArray<T*> GetActors()
	{
		TArray<T*> Actors;
		for (TObjectIterator<T> It; It; ++It)
		{
			if (It->IsActorInitialized() && !It->IsPendingKill())
			{
				Actors.Add(*It);
			}
		}
		return Actors;
	}

	template<class T>
	T* GetRandomActor()
	{
		const TArray<T*> Actors = GetActors<T>();
		return Actors.Num() > 0 ? Actors[FMath::Rand() % Actors.Num()] : nullptr;
	}

	/** Distance that counts a difference in height 100 times, so things on the same floor are always nearer. */
	float FloorDistance(const FVector& A, const FVector& B);

	template<class T>
	T* GetNearest(const TArray<T*>& Actors, const FVector& Location)
	{
		T* Nearest = nullptr;
		float NearestDistance = 0.0f;
		for (T* Actor : Actors)
		{
			const float Distance = FloorDistance(Actor->GetActorLocation(), Location);
			if (!Nearest || Distance < NearestDistance)
			{
				Nearest = Actor;
				NearestDistance = Distance;
			}
		}
		return Nearest;
	}

	/** Items the neighbour can use: on the floor, not held, not hidden from him, with one of these tags ("a,b"; empty = any). */
	bool IsUsable(const AFlatActor* Item, const FString& Tags);

	template<class T>
	TArray<T*> GetUsable(const FString& Tags)
	{
		TArray<T*> Items;
		for (T* Item : GetActors<T>())
		{
			if (IsUsable(Item, Tags))
			{
				Items.Add(Item);
			}
		}
		return Items;
	}

	AFlatActor* GetRandomItem(const FString& Tags);
	AFlatActor* GetNearestItem(const FString& Tags, const FVector& Location);

	/** A random point of this type, or nullptr. */
	APoint* GetRandomPoint(EPointType Type);

	ACaller* GetNearestCaller(const FVector& Location);
	AOutDoors* GetNearestOutDoors(const FVector& Location);

	/** The elevator that contains this point, or nullptr. */
	AElevator* GetElevatorAround(const FVector& Location);

	/** Middle of the actor. */
	FVector GetCenter(const AActor* Actor);

	/** Points out of the front of a door. */
	FVector GetDoorNormal(const ADoor* Door);

	float GetYaw(const FVector& From, const FVector& To);
}
