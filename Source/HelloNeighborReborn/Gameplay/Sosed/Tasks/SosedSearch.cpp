// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/World/LogicVolume.h"

float SosedSearch::FloorDistance(const FVector& A, const FVector& B)
{
	return FMath::Sqrt(FMath::Square(A.X - B.X) + FMath::Square(A.Y - B.Y) + FMath::Square((A.Z - B.Z) * 100.0f));
}

bool SosedSearch::IsUsable(const AFlatActor* Item, const FString& Tags)
{
	if ((Item->FlatComponent->Type == EFlatType::FT_Physic && Item->FlatComponent->Mode != EFlatMode::FM_Free)
		|| ALogicVolume::IsInside(EVolumeType::VT_NoVisible, Item->GetActorLocation()))
	{
		return false;
	}

	TArray<FString> TagList;
	Tags.ParseIntoArray(TagList, TEXT(","), true);
	for (const FString& Tag : TagList)
	{
		if (Item->ActorHasTag(FName(*Tag)))
		{
			return true;
		}
	}
	return TagList.Num() == 0;
}

AFlatActor* SosedSearch::GetRandomItem(const FString& Tags)
{
	const TArray<AFlatActor*> Items = GetUsable<AFlatActor>(Tags);
	return Items.Num() > 0 ? Items[FMath::Rand() % Items.Num()] : nullptr;
}

AFlatActor* SosedSearch::GetNearestItem(const FString& Tags, const FVector& Location)
{
	return GetNearest(GetUsable<AFlatActor>(Tags), Location);
}

APoint* SosedSearch::GetRandomPoint(EPointType Type)
{
	TArray<APoint*> Points;
	for (APoint* Point : GetActors<APoint>())
	{
		if (Point->Type == Type)
		{
			Points.Add(Point);
		}
	}
	return Points.Num() > 0 ? Points[FMath::Rand() % Points.Num()] : nullptr;
}

template<class T>
static T* GetNearestByCenter(const FVector& Location)
{
	T* Nearest = nullptr;
	float NearestDistance = 0.0f;
	for (T* Actor : SosedSearch::GetActors<T>())
	{
		const float Distance = FVector::Dist(SosedSearch::GetCenter(Actor), Location);
		if (!Nearest || Distance < NearestDistance)
		{
			Nearest = Actor;
			NearestDistance = Distance;
		}
	}
	return Nearest;
}

ACaller* SosedSearch::GetNearestCaller(const FVector& Location)
{
	return GetNearestByCenter<ACaller>(Location);
}

AOutDoors* SosedSearch::GetNearestOutDoors(const FVector& Location)
{
	return GetNearestByCenter<AOutDoors>(Location);
}

AElevator* SosedSearch::GetElevatorAround(const FVector& Location)
{
	for (AElevator* Elevator : GetActors<AElevator>())
	{
		if (Elevator->GetRootComponent() && Elevator->GetRootComponent()->Bounds.GetBox().IsInside(Location))
		{
			return Elevator;
		}
	}
	return nullptr;
}

FVector SosedSearch::GetCenter(const AActor* Actor)
{
	return Actor->GetRootComponent() ? Actor->GetRootComponent()->Bounds.Origin : FVector::ZeroVector;
}

FVector SosedSearch::GetDoorNormal(const ADoor* Door)
{
	FRotator Rotation = Door->GetActorRotation();
	Rotation.Yaw += Door->bFrontal ? 90.0f : -90.0f;
	return Rotation.Vector();
}

float SosedSearch::GetYaw(const FVector& From, const FVector& To)
{
	return (To - From).GetSafeNormal().Rotation().Yaw;
}
