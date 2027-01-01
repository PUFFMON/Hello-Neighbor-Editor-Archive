// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "GestMgr.generated.h"

struct FGestEvent
{
	/** Mouse position in the window. */
	FVector2D Position;
	FVector2D Unknown_08;

	/** 0 = pressed, 1 = released, 2 = moved or held, 3 = clicked. */
	int32 Type;
};

struct FGestButton
{
	int32 bDown;
	FVector2D DownPosition;

	// What happened in this frame, or nullptr
	FGestEvent* Pressed;
	FGestEvent* Released;
	FGestEvent* Moved;
	FGestEvent* Clicked;
};

/** Mouse clicks for the pages of the main menu. Spawned by AMainmenuHUD. */
UCLASS()
class HELLONEIGHBORREBORN_API AGestMgr : public AActor
{
	GENERATED_BODY()

public:
	AGestMgr();
	virtual void BeginDestroy() override;
	virtual void Tick(float DeltaSeconds) override;

	static AGestMgr* Get();

	/** Whoever reacted to the mouse calls this, so nobody else does. */
	void ClearEvents();

	/** Left and right mouse button. */
	FGestButton Buttons[2];
};
