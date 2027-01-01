// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Framework/GestMgr.h"

AGestMgr::AGestMgr()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGestMgr::BeginDestroy()
{
	Super::BeginDestroy();
	ClearEvents();
}

AGestMgr* AGestMgr::Get()
{
	return FindFirstActor<AGestMgr>();
}

void AGestMgr::ClearEvents()
{
	for (FGestButton& Button : Buttons)
	{
		FGestEvent** Events[] = { &Button.Pressed, &Button.Released, &Button.Moved, &Button.Clicked };
		for (FGestEvent** Event : Events)
		{
			delete *Event;
			*Event = nullptr;
		}
	}
}

static FGestEvent* NewGestEvent(const FVector2D& Position, int32 Type)
{
	FGestEvent* Event = new FGestEvent();
	Event->Position = Position;
	Event->Unknown_08 = FVector2D::ZeroVector;
	Event->Type = Type;
	return Event;
}

void AGestMgr::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ClearEvents();

	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	FVector2D Mouse;
	if (!PlayerController || !LocalPlayer || !LocalPlayer->ViewportClient || !LocalPlayer->ViewportClient->GetMousePosition(Mouse))
	{
		return;
	}

	const FKey Keys[2] = { EKeys::LeftMouseButton, EKeys::RightMouseButton };
	for (int32 Index = 0; Index < 2; ++Index)
	{
		FGestButton& Button = Buttons[Index];
		if (PlayerController->IsInputKeyDown(Keys[Index]))
		{
			if (!Button.bDown)
			{
				Button.bDown = 1;
				Button.DownPosition = Mouse;
				Button.Pressed = NewGestEvent(Mouse, 0);
			}
			Button.Moved = NewGestEvent(Mouse, 2);
		}
		else if (Button.bDown)
		{
			Button.bDown = 0;
			Button.Released = NewGestEvent(Mouse, 1);
			Button.Moved = NewGestEvent(Mouse, 2);
			if ((Button.DownPosition - Mouse).Size() < 5.0f)
			{
				Button.Clicked = NewGestEvent(Mouse, 3);
			}
		}
	}
}
