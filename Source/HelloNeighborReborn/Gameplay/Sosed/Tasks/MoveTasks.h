// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "AITypes.h"
#include "AI/Navigation/NavigationTypes.h"
#include "Gameplay/Sosed/Tasks/SosedTask.h"
#include "Navigation/PathFollowingComponent.h"

class ADoor;
class AElevator;
class AMechanic;
class AOutDoors;
class ASwitcher;
class USosedPathFollowingComponent;

/** Walks straight to a point without the navigation, for the steps in and out of the elevator. */
class FMoveDirTask : public FSosedTask
{
public:
	FMoveDirTask(ASosed* InSosed, const FVector& InTarget);
	FMoveDirTask(ASosed* InSosed, const FVector& InTarget, float InYaw);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	FVector Target;

	/** Way that was left in the last frame. */
	FVector LastDelta;
	float StuckTime;
	bool bHasYaw;
	float Yaw;
};

/** Walks along one path. Pushes loose items out of the way if he gets stuck. */
class FMoveLowTask : public FSosedTask
{
public:
	FMoveLowTask(ASosed* InSosed, const FVector& InLocation, bool bInStatic);
	FMoveLowTask(ASosed* InSosed, AActor* InTarget, bool bInStatic);
	virtual ~FMoveLowTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	UPathFollowingComponent* PathFollowing;
	FVector Location;

	/** Point on the navigation near the target. */
	FVector Goal;
	TWeakObjectPtr<AActor> Target;

	/** 1 = a path without doors, gates and elevators. */
	int32 bStatic;
	FDelegateHandle MoveFinishedHandle;
	FAIRequestID MoveRequest;
	uint32 PathQuery;
	float StuckTime;
	TSharedPtr<FNavigationQueryFilter> Filter;

private:
	void FindPath();
	void PushItems();
	void OnPathFound(FNavPathSharedPtr Path, ENavigationQueryResult::Type Result);
	void OnMoveFinished(FAIRequestID Request, EPathFollowingResult::Type Result);

	/** Random points around Origin, wider and wider; takes the nearest one from which Origin can be reached. */
	bool FindPointNear(const FVector& Origin, float MaxRadius, FVector& OutPoint) const;

	/** Is there nothing between the two points? */
	bool CanReach(const FVector& A, const FVector& B) const;

	static void OnPathFoundStatic(uint32 Query, ENavigationQueryResult::Type Result, FNavPathSharedPtr Path);
};

/** Walks to a place: opens doors, throws switches, jumps through windows and takes the elevator on the way. */
class FMoveTask : public FSosedTask
{
public:
	FMoveTask(ASosed* InSosed, const FVector& InLocation);
	FMoveTask(ASosed* InSosed, const FVector& InLocation, float InYaw);
	FMoveTask(ASosed* InSosed, AActor* InTarget);
	virtual ~FMoveTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;

	/** A plain pointer in the exe, so it is aligned like one. */
	alignas(8) TWeakObjectPtr<AActor> Target;
	FVector Location;
	FDelegateHandle PathSegmentHandle;
	USosedPathFollowingComponent* PathFollowing;

	/** Opens the gate that is in the way. */
	ASwitcher* Switcher;
	AMechanic* Mechanic;
	TDoubleLinkedList<ASwitcher*> TriedSwitchers;
	bool bHasYaw;
	float Yaw;

private:
	void Init();
	FMoveLowTask* NewMoveLow(bool bStatic) const;
	void UseSwitcher();
	void OnPathSegment(int32 Index, FNavPathSharedPtr Path);
	ADoor* FindClosedDoor(const FVector& Point) const;
	AMechanic* FindClosedMechanic(const FVector& Point) const;

	/** The switch behind this item that is off but has power. */
	static ASwitcher* FindSwitcher(const AActor* Item);
};

/** Jumps to a point, also through a window. */
class FJumpTask : public FSosedTask
{
public:
	FJumpTask(ASosed* InSosed, const FVector& InTarget);
	virtual void Tick(float DeltaSeconds) override;
	virtual bool CanLeave() const override { return false; }
	virtual void Start() override;

	int32 State;
	float Height;
	FVector Target;
	FVector From;
	float SpeedZ;
	float Speed;
	float TotalTime;
	float Time;
	FVector Direction;

private:
	void BreakWindows();
};

/** Opens a door, or breaks it if a chair is in front of it. */
class FDoorTask : public FSosedTask
{
public:
	FDoorTask(ASosed* InSosed, ADoor* InDoor);
	virtual ~FDoorTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual bool CanLeave() const override { return false; }
	virtual void Start() override;

	int32 State;
	ADoor* Door;
	float Time;
	int32 bOpened;
	int32 Knocks;
	int32 bKnocked;

private:
	void BreakDoor();
};

class FElevatorTask : public FSosedTask
{
public:
	FElevatorTask(ASosed* InSosed, const FVector& InTarget);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	FVector Target;
	FVector From;
	AOutDoors* OutDoors;
	AElevator* Elevator;
};
