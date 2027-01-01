// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Sosed/Tasks/SosedTask.h"

class ABed;
class AMantrap;
class AMechanic;
class AStand;
class UAnimationAsset;

/** Plays an animation a number of times; -1 = until another task follows. */
class FAnimTask : public FSosedTask
{
public:
	FAnimTask(ASosed* InSosed, UAnimationAsset* InAnimation, int32 InLoops, bool bInResetAnimation);
	virtual ~FAnimTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 Loops;

	/** Back to the animation blueprint afterwards. */
	bool bResetAnimation;
	UAnimationAsset* Animation;
};

class FWaitTask : public FSosedTask
{
public:
	FWaitTask(ASosed* InSosed, float InTime);
	virtual void Tick(float DeltaSeconds) override;

	float Time;
};

/** Waits until a gate has reached its other end, or until the first door of a cabinet has opened or closed. */
class FWaitChangeTask : public FSosedTask
{
public:
	FWaitChangeTask(ASosed* InSosed, AMechanic* InMechanic);
	FWaitChangeTask(ASosed* InSosed, AStand* InStand);
	virtual void Tick(float DeltaSeconds) override;

	AMechanic* Mechanic;
	AStand* Stand;

	/** How it was at the start, the other way round. */
	TArray<bool> bBefore;
};

/** Uses an item, like a switch. */
class FActionTask : public FSosedTask
{
public:
	FActionTask(ASosed* InSosed, AFlatActor* InTarget, AMechanic* InMechanic);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;

	/** Moved by the switch. He waits until it is done. */
	AMechanic* Mechanic;
	AFlatActor* Target;
};

/** Goes somewhere and looks around in random directions. */
class FLookAroundTask : public FSosedTask
{
public:
	FLookAroundTask(ASosed* InSosed, const FVector& InLocation, float InTime);
	FLookAroundTask(ASosed* InSosed, float InTime);
	FLookAroundTask(ASosed* InSosed, AActor* InTarget, float InTime);
	virtual ~FLookAroundTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	TWeakObjectPtr<AActor> Target;
	int32 State;
	float Time;

	/** Time until he looks in another direction. */
	float TurnTime;
	FVector Location;
};

/** Brings an item back to where it was at the start of the round. */
class FRestoreTask : public FSosedTask
{
public:
	FRestoreTask(ASosed* InSosed, AFlatActor* InItem);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	TWeakObjectPtr<AFlatActor> Item;
};

/** Picks an item up, out of a cabinet if necessary. */
class FTakeTask : public FSosedTask
{
public:
	FTakeTask(ASosed* InSosed, AFlatActor* InItem, bool bInFirstHand);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;

	/** A plain pointer in the exe, so it is aligned like one. */
	alignas(8) TWeakObjectPtr<AFlatActor> Item;

	/** The cabinet the item is in. */
	AStand* Stand;
	bool bFirstHand;

private:
	void TakeItem();
};

/** Stuck in a bear trap. */
class FMantrapTask : public FSosedTask
{
public:
	FMantrapTask(ASosed* InSosed, AMantrap* InMantrap);
	virtual void Tick(float DeltaSeconds) override;
	virtual bool CanLeave() const override { return false; }
	virtual void Start() override;

	AMantrap* Mantrap;
};

class FSlippingToBananaTask : public FSosedTask
{
public:
	FSlippingToBananaTask(ASosed* InSosed, int32 InState, float InDuration, AActor* InBanana);
	virtual void Tick(float DeltaSeconds) override;
	virtual bool CanLeave() const override { return false; }
	virtual void Start() override;

	/** 0 = falls down, 1 = only slips. */
	int32 State;

	/** Not used by the original either. */
	float Duration;
	AActor* Banana;
};

/** Looks into a cupboard and drags the player out. */
class FInsideCupboardTask : public FSosedTask
{
public:
	FInsideCupboardTask(ASosed* InSosed, AStand* InCupboard);
	virtual ~FInsideCupboardTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AStand* Cupboard;

private:
	void CatchHuman();
};

/** Looks under a bed and drags the player out. */
class FUnderBedTask : public FSosedTask
{
public:
	FUnderBedTask(ASosed* InSosed, ABed* InBed);
	virtual ~FUnderBedTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	ABed* Bed;
};
