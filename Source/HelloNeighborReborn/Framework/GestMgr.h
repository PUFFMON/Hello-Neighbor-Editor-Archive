// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "GestMgr.generated.h"

enum class EGestType : uint8
{
	EGT_Begin,
	EGT_End,
	EGT_Touch,
	EGT_Click,
	EGT_MAX,
};

enum class EButtonType : uint8
{
	EBT_Left,
	EBT_Right,
	EBT_MAX,
};

struct CGest
{
	FVector2D posite;
	FVector2D delta;
	EGestType getsType;

	CGest(EGestType _getsType, const FVector2D& _posite, const FVector2D& _delta);
	CGest(EGestType _getsType, const FVector2D& _posite);
	const FVector2D& GetPosite();
	float GetPositeX();
	float GetPositeY();
	const FVector2D& GetDelta();
	float GetDeltaX();
	float GetDeltaY();
	EGestType GetType();
};

UCLASS()
class HELLONEIGHBORREBORN_API AGestMgr : public AActor
{
	GENERATED_BODY()

public:
	AGestMgr();
	virtual void Tick(float DeltaTime) override;
	CGest* GetGest(EGestType gestType, EButtonType buttonType);
	void DropAll();
	void SetCursorPosite(float x, float y);
	void SetCursorPosite(const FVector2D& posite);
	static AGestMgr* FindGestMgr();
	struct FGestData
	{
		bool pressed;
		FVector2D beginPosite;
		CGest* gests[4];
	};

private:
	FGestData gestsData[2];
};
