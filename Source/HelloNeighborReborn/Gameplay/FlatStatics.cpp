// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/FlatStatics.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Room.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Stereo.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "UMG/Cursor.h"

TArray<ARoom*> UFlatStatics::Rooms;

ARoom* UFlatStatics::FindRoom(const FVector& point)
{
	for (ARoom* iter : Rooms)
	{
		for (int32 i = 0; i < iter->GetRegionsCount(); ++i)
		{
			if (iter->GetRegion(i)->Bounds.GetBox().IsInside(point))
			{
				return iter;
			}
		}
	}
	return nullptr;
}

ARoom* UFlatStatics::FindRoom(ADoor* pDoor)
{
	for (ARoom* iter : Rooms)
	{
		if (iter->GetDoors().Contains(pDoor))
		{
			return iter;
		}
	}
	return nullptr;
}

ARoom* UFlatStatics::FindRoom(AWindow* pWindow)
{
	for (ARoom* iter : Rooms)
	{
		if (iter->FindWindow(pWindow))
		{
			return iter;
		}
	}
	return nullptr;
}

float UFlatStatics::CalcPathDistance(const FVector& point1, const FVector& point2)
{
	const float dist2d = (point1 - point2).Size2D();
	ARoom* pRoom1 = FindRoom(point1);
	ARoom* pRoom2 = FindRoom(point2);
	const int32 floor1 = pRoom1 ? pRoom1->GetFloor() : 0;
	const int32 floor2 = pRoom2 ? pRoom2->GetFloor() : 0;
	const float floorKoef = FMath::Abs(floor1 - floor2);
	const float roomDelta = pRoom1 == pRoom2 ? 0.0f : 1000.0f;
	return floorKoef * 3000.0f + dist2d + roomDelta;
}

float UFlatStatics::CalcPathDistance(AActor* pActor, AActor* pActor2)
{
	return CalcPathDistance(pActor->GetRootComponent()->Bounds.Origin, pActor2->GetRootComponent()->Bounds.Origin);
}

bool UFlatStatics::IsObjectAvailable(AFlatActor* pObject)
{
	if (pObject->FlatComponent->Type != EFlatType::FT_Physic)
	{
		return true;
	}
	switch (pObject->FlatComponent->Mode)
	{
	case EFlatMode::FM_Free:
	case EFlatMode::FM_Fixed:
	case EFlatMode::FM_Suspend:
		return !ALogicVolume::Check(EVolumeType::VT_NoVisible, pObject);
	default:
		return false;
	}
}

bool UFlatStatics::CheckIsObstacle(AActor* pActor)
{
	const FVector Size = pActor->GetRootComponent()->Bounds.GetBox().GetSize();
	return Size.X > 150.0f || Size.Y > 150.0f;
}

bool UFlatStatics::CheckIsWall(AActor* pActor)
{
	const FVector Size = pActor->GetRootComponent()->Bounds.GetBox().GetSize();
	return Size.X > 150.0f || Size.Y > 150.0f;
}

int32 UFlatStatics::CalcWallsCount(UWorld* pWorld, const FVector& point1, const FVector& point2)
{
	int32 count = 0;
	const FVector direction = (point2 - point1).GetSafeNormal();
	FVector curPoint = point1;
	FHitResult hit;
	while (pWorld->LineTraceSingleByChannel(hit, curPoint, point2, ECC_PhysicsBody))
	{
		if (hit.GetActor() && CheckIsWall(hit.GetActor()))
		{
			++count;
		}
		// Go on behind the wall.
		curPoint = hit.ImpactPoint + direction * 50.0f;
		if (((point2 - curPoint) | direction) <= 0.0f)
		{
			break;
		}
		hit = FHitResult();
	}
	return count;
}

bool UFlatStatics::CalcVisibled(UWorld* pWorld, const FVector& testPoint, const FVector& fromPoint, const FVector& direction, float maxDistance, float maxAngleWidth, float maxAngleHeight, TArray<AActor*>* pIgnoredActors)
{
	if (FVector::Dist(testPoint, fromPoint) > maxDistance)
	{
		return false;
	}
	FHitResult hit;
	FCollisionQueryParams params;
	if (pIgnoredActors)
	{
		params.AddIgnoredActors(*pIgnoredActors);
	}
	if (pWorld->LineTraceSingleByChannel(hit, fromPoint, testPoint, ECC_GameTraceChannel4, params))
	{
		return false;
	}
	const FVector current = (testPoint - fromPoint).GetSafeNormal();
	const float dotHor = direction.X * current.X + direction.Y * current.Y;
	// The look direction in the vertical plane that holds the point.
	const FVector Side = (direction ^ FVector::UpVector).GetSafeNormal();
	const float dotVer = direction | (current - Side * (current | Side));
	if (maxAngleWidth < 360.0f && dotHor <= 0.0f)
	{
		return false;
	}
	if (FMath::Acos(dotHor) > FMath::DegreesToRadians(maxAngleWidth * 0.5f))
	{
		return false;
	}
	if (maxAngleHeight < 360.0f && dotVer <= 0.0f)
	{
		return false;
	}
	return FMath::Acos(dotVer) <= FMath::DegreesToRadians(maxAngleHeight * 0.5f);
}

bool UFlatStatics::CalcVisibled(UWorld* pWorld, const FVector& testPoint, const FVector& fromPoint, float maxDistance, TArray<AActor*>* pIgnoredActors)
{
	if (FVector::Dist(testPoint, fromPoint) > maxDistance)
	{
		return false;
	}
	FHitResult hit;
	FCollisionQueryParams params;
	if (pIgnoredActors)
	{
		params.AddIgnoredActors(*pIgnoredActors);
	}
	return !pWorld->LineTraceSingleByChannel(hit, fromPoint, testPoint, ECC_GameTraceChannel4, params);
}

bool UFlatStatics::CalcVisibled(UWorld* pWorld, AFlatActor* pObject, const FVector& fromPoint, float maxDistance, TArray<AActor*>* pIgnoredActors)
{
	const FBox box = pObject->GetPrimitiveComponent()->Bounds.GetBox();
	// The point of the box nearest to the viewer, at the top, then the middle.
	FVector location = box.GetCenter();
	location.Z = box.Max.Z;
	for (int32 i = 0; i < 2; ++i)
	{
		location[i] = FMath::Clamp(fromPoint[i], box.Min[i], box.Max[i]);
	}
	TArray<AActor*> ignoreds;
	if (pIgnoredActors)
	{
		ignoreds = *pIgnoredActors;
	}
	ignoreds.AddUnique(pObject);
	return CalcVisibled(pWorld, location, fromPoint, maxDistance, &ignoreds) || CalcVisibled(pWorld, box.GetCenter(), fromPoint, maxDistance, &ignoreds);
}

/** True when a playing stereo near the point covers other sounds. */
static bool IsCoveredByStereo(const FVector& location, AFlatActor* pSource)
{
	AStereo* pStereo = FindNearObject<AStereo>(FString(), location, Cast<AStereo>(pSource));
	return pStereo && pStereo->GetElectricComponent()->IsElectricityExists() && FVector::Dist(location, pStereo->GetCenter()) <= pStereo->Radius;
}

void UFlatStatics::PlaySound(UWorld* pWorld, const FSound& sound, AFlatActor* pSource, bool realPlay, const FVector& playLocation, bool sosedNotify, const FVector& notifyLocation)
{
	if (realPlay)
	{
		UGameplayStatics::PlaySoundAtLocation(pWorld, sound.Sound, playLocation, 1.0f, 1.0f, 0.0f);
	}
	if (!sosedNotify)
	{
		return;
	}
	ASosed* pSosed = ASosed::FindSosed();
	if (!pSosed || (pSource && (pSource == pSosed->GetFromSocket(ESosedSocket::SS_Hand) || pSource == pSosed->GetFromSocket(ESosedSocket::SS_Belt))))
	{
		return;
	}
	if (ALogicVolume::Check(EVolumeType::VT_NoVisible, notifyLocation))
	{
		return;
	}
	if (IsCoveredByStereo(notifyLocation, pSource) || IsCoveredByStereo(pSosed->GetActorLocation(), pSource))
	{
		return;
	}
	float maxDistance = MAX_FLT;
	if (sound.Category == ESoundCategory::FSC_Silent)
	{
		maxDistance = pSosed->Head.SilentDistance;
	}
	else if (sound.Category == ESoundCategory::FSC_Loud)
	{
		maxDistance = pSosed->Head.LoudDistance;
	}
	const FVector vSosedPos = pSosed->GetActorLocation();
	const int32 walls = CalcWallsCount(pWorld, notifyLocation, vSosedPos);
	float distance = FVector::Dist(vSosedPos, notifyLocation);
	if (walls > 0)
	{
		distance += 100.0f + (walls - 1) * 300.0f;
	}
	if (distance <= maxDistance && pSosed->GetBehavior())
	{
		pSosed->ListenSound(sound, notifyLocation, pSource);
	}
}

void UFlatStatics::HumanToMatinee(ACameraActor* pCamera, bool teleport)
{
	AHuman* pHuman = AHuman::FindHuman();
	APlayerController* pController = Cast<APlayerController>(pHuman->Controller);
	pController->SetViewTarget(pHuman);
	if (teleport)
	{
		const FRotator rotation(0.0f, pCamera->GetActorRotation().Yaw, 0.0f);
		FVector location = pCamera->GetActorLocation();
		location.Z -= pHuman->Camera->GetComponentLocation().Z - pHuman->GetActorLocation().Z - 10.0f;
		pHuman->SetActorLocation(location);
		pHuman->SetActorRotation(rotation);
		pController->SetControlRotation(rotation);
	}
	pController->GetPawn()->EnableInput(pController);
	pController->bCinematicMode = false;
	pHuman->GetCharacterMovement()->Activate(false);
	pHuman->SetActorHiddenInGame(false);
	if (UCursor::GetInstance())
	{
		UCursor::GetInstance()->Show();
	}
}

void UFlatStatics::PlayMatinee(AMatineeActor* pActor, ACameraActor* pCamera)
{
	AHuman* pHuman = AHuman::FindHuman();
	APlayerController* pController = Cast<APlayerController>(pHuman->Controller);
	pController->SetViewTarget(pCamera);
	pController->GetPawn()->DisableInput(pController);
	pController->bCinematicMode = true;
	pHuman->GetCharacterMovement()->Deactivate();
	pHuman->SetActorHiddenInGame(true);
	if (UCursor::GetInstance())
	{
		UCursor::GetInstance()->Hide();
	}
	pActor->SetPosition(0.0f, true);
	pActor->Play();
}

FVector UFlatStatics::ProjDown(UWorld* pWorld, const FVector& point)
{
	FHitResult hit;
	return pWorld->LineTraceSingleByChannel(hit, point, point - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody) ? hit.ImpactPoint : point;
}

FVector UFlatStatics::ProjDown(UWorld* pWorld, AActor* pActor)
{
	return ProjDown(pWorld, pActor->GetActorLocation());
}

void UFlatStatics::SetRooms(const TArray<ARoom*>& AllRooms)
{
	Rooms = AllRooms;
}
