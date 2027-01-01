// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "FlatStatics.generated.h"

class AActor;
class ACameraActor;
class ADoor;
class AFlatActor;
class AMatineeActor;
class ARoom;
class AWindow;
class UWorld;

UCLASS()
class HELLONEIGHBORREBORN_API UFlatStatics : public UObject
{
	GENERATED_BODY()

public:
	UFlatStatics(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
	{
	}

	static ARoom* FindRoom(AWindow* pWindow);
	static ARoom* FindRoom(ADoor* pDoor);
	static ARoom* FindRoom(const FVector& point);
	static float CalcPathDistance(AActor* pActor, AActor* pActor2);
	static float CalcPathDistance(const FVector& point1, const FVector& point2);
	static bool CheckIsObstacle(AActor* pActor);
	static bool CheckIsWall(AActor* pActor);
	static int32 CalcWallsCount(UWorld* pWorld, const FVector& point1, const FVector& point2);
	static void PlaySound(UWorld* pWorld, const FSound& sound, AFlatActor* pSource, bool realPlay, const FVector& playLocation, bool sosedNotify, const FVector& notifyLocation);
	static bool CalcVisibled(UWorld* pWorld, AFlatActor* pObject, const FVector& fromPoint, float maxDistance, TArray<AActor*>* pIgnoredActors);
	static bool CalcVisibled(UWorld* pWorld, const FVector& testPoint, const FVector& fromPoint, float maxDistance, TArray<AActor*>* pIgnoredActors);
	static bool CalcVisibled(UWorld* pWorld, const FVector& testPoint, const FVector& fromPoint, const FVector& direction, float maxDistance, float maxAngleWidth, float maxAngleHeight, TArray<AActor*>* pIgnoredActors);
	static void HumanToMatinee(ACameraActor* pCamera, bool teleport);
	static void PlayMatinee(AMatineeActor* pActor, ACameraActor* pCamera);
	static bool IsObjectAvailable(AFlatActor* pObject);
	static FVector ProjDown(UWorld* pWorld, const FVector& point);
	static FVector ProjDown(UWorld* pWorld, AActor* pActor);
	static void SetRooms(const TArray<ARoom*>& AllRooms);

private:
	static TArray<ARoom*> Rooms;
};
