#pragma once

#include "HNTypes.h"
#include "GestMgr.generated.h"

struct FGestEvent
{
	FVector2D Position;
	FVector2D Delta;
	uint8 Type;

	FGestEvent(const FVector2D& InPosition, uint8 InType)
		: Position(InPosition), Delta(FVector2D::ZeroVector), Type(InType)
	{
	}
};

struct FGestState
{
	bool bPressed;
	FVector2D StartPosition;
	FGestEvent* Events[4];

	FGestState()
		: bPressed(false)
	{
		Events[0] = nullptr;
		Events[1] = nullptr;
		Events[2] = nullptr;
		Events[3] = nullptr;
	}
};

UCLASS()
class HELLONEIGHBORREBORN_API AGestMgr : public AActor
{
	GENERATED_BODY()

public:
	AGestMgr();

	virtual void Tick(float DeltaSeconds) override;

	static AGestMgr* FindGestMgr();
	void Empty();

	FGestState m_States[2];
};