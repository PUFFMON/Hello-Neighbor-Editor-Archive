// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Framework/GestMgr.h"

#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "UnrealClient.h"
#include "UObject/UObjectIterator.h"

CGest::CGest(EGestType _getsType, const FVector2D& _posite, const FVector2D& _delta)
{
	getsType = _getsType;
	posite = _posite;
	delta = _delta;
}

CGest::CGest(EGestType _getsType, const FVector2D& _posite)
{
	getsType = _getsType;
	posite = _posite;
	delta = FVector2D::ZeroVector;
}

const FVector2D& CGest::GetPosite()
{
	return posite;
}

float CGest::GetPositeX()
{
	return posite.X;
}

float CGest::GetPositeY()
{
	return posite.Y;
}

const FVector2D& CGest::GetDelta()
{
	return delta;
}

float CGest::GetDeltaX()
{
	return delta.X;
}

float CGest::GetDeltaY()
{
	return delta.Y;
}

EGestType CGest::GetType()
{
	return getsType;
}

AGestMgr::AGestMgr()
{
	PrimaryActorTick.bCanEverTick = true;
	for (FGestData& Data : gestsData)
	{
		Data.pressed = false;
		Data.beginPosite = FVector2D::ZeroVector;
		for (CGest*& pGest : Data.gests)
		{
			pGest = nullptr;
		}
	}
}

void AGestMgr::DropAll()
{
	for (FGestData& Data : gestsData)
	{
		for (CGest*& pGest : Data.gests)
		{
			delete pGest;
			pGest = nullptr;
		}
	}
}

void AGestMgr::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DropAll();

	APlayerController* pController = GetWorld()->GetFirstPlayerController();
	ULocalPlayer* pPlayer = pController ? pController->GetLocalPlayer() : nullptr;
	FVector2D Mouse;
	if (!pPlayer || !pPlayer->ViewportClient || !pPlayer->ViewportClient->GetMousePosition(Mouse))
	{
		return;
	}

	const FKey Keys[2] = { EKeys::LeftMouseButton, EKeys::RightMouseButton };
	for (int32 i = 0; i < 2; ++i)
	{
		FGestData& Data = gestsData[i];
		if (pController->IsInputKeyDown(Keys[i]))
		{
			if (!Data.pressed)
			{
				Data.pressed = true;
				Data.beginPosite = Mouse;
				Data.gests[(int32)EGestType::EGT_Begin] = new CGest(EGestType::EGT_Begin, Mouse);
			}
			Data.gests[(int32)EGestType::EGT_Touch] = new CGest(EGestType::EGT_Touch, Mouse);
		}
		else if (Data.pressed)
		{
			Data.pressed = false;
			const FVector2D Delta = Mouse - Data.beginPosite;
			Data.gests[(int32)EGestType::EGT_End] = new CGest(EGestType::EGT_End, Mouse);
			Data.gests[(int32)EGestType::EGT_Touch] = new CGest(EGestType::EGT_Touch, Mouse);
			if (Delta.Size() < 5.0f)
			{
				Data.gests[(int32)EGestType::EGT_Click] = new CGest(EGestType::EGT_Click, Mouse);
			}
		}
	}
}

CGest* AGestMgr::GetGest(EGestType gestType, EButtonType buttonType)
{
	return gestsData[(int32)buttonType].gests[(int32)gestType];
}

void AGestMgr::SetCursorPosite(float x, float y)
{
	APlayerController* pController = GetWorld()->GetFirstPlayerController();
	ULocalPlayer* pPlayer = pController ? pController->GetLocalPlayer() : nullptr;
	if (pPlayer && pPlayer->ViewportClient && pPlayer->ViewportClient->Viewport)
	{
		pPlayer->ViewportClient->Viewport->SetMouse((int32)x, (int32)y);
	}
}

void AGestMgr::SetCursorPosite(const FVector2D& posite)
{
	SetCursorPosite(posite.X, posite.Y);
}

AGestMgr* AGestMgr::FindGestMgr()
{
	AGestMgr* pResult = nullptr;
	for (TObjectIterator<AGestMgr> It; It; ++It)
	{
		pResult = *It;
	}
	return pResult;
}
