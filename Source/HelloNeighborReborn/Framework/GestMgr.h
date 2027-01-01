// AGestMgr: size 0x3E8 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "GestMgr.generated.h"

// A mouse gesture event of one tick, size 0x14
struct FGestEvent
{
	FVector2D Position;   // 0x0
	FVector2D Delta;   // 0x8
	// 0: pressed, 1: released, 2: held (every tick while pressed and at the release), 3: clicked (released within 5
	// pixels of where it was pressed)
	uint8 Type;   // 0x10

	FGestEvent(const FVector2D& InPosition, uint8 InType)
		: Position(InPosition), Delta(FVector2D::ZeroVector), Type(InType)
	{
	}
};

// One mouse button: its events of this tick (indexed by type, null when none), size 0x30
struct FGestState
{
	bool bPressed;   // 0x0
	FVector2D StartPosition;   // 0x4
	FGestEvent* Events[4];   // 0x10

	FGestState()
		: bPressed(false)
	{
		Events[0] = nullptr;
		Events[1] = nullptr;
		Events[2] = nullptr;
		Events[3] = nullptr;
	}
};

// Turns the mouse buttons (left, right) into gesture events each tick; whoever uses the events of a tick empties them
UCLASS()
class HELLONEIGHBORREBORN_API AGestMgr : public AActor
{
	GENERATED_BODY()

public:
	AGestMgr();

	virtual void Tick(float DeltaSeconds) override;

	static AGestMgr* FindGestMgr();
	// Deletes the events of this tick
	void Empty();

	FGestState m_States[2];   // 0x388
};