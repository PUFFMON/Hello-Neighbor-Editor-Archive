// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Sosed/Tasks/SosedTask.h"

class ADoor;
class ARadio;
class ASimple;
class ATV;
class AWindow;
struct FTrapPlace;

/** Everyday life: does random things in the house until something is wrong. */
class FIdleTask : public FSosedTask
{
public:
	FIdleTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual bool HearSound(const FSound& Sound, const FVector& Location, AActor* Source) override;
	virtual bool SeeItem(AFlatActor* Item) override;
	virtual int32 GetType() const override { return 1; }
	virtual void Start() override;

	/** After a sound he turns around when this has run out. */
	float ListenTime;
};

/** Searches the house for the player. */
class FHuntTask : public FSosedTask
{
public:
	FHuntTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual bool HearSound(const FSound& Sound, const FVector& Location, AActor* Source) override;
	virtual bool SeeItem(AFlatActor* Item) override;
	virtual void Start() override;

	int32 Count;
	int32 MaxCount;

	/** 0 = not started, 1 = patrol, 2 = checks an item, 3 = checks a sound, 4 = walks through the house, 5 = ambush. */
	int32 State;
};

/** Sees the player and goes after them. */
class FAttackTask : public FSosedTask
{
public:
	FAttackTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual int32 GetType() const override { return 3; }
	virtual void Start() override;

	int32 State;
	float PlanTime;

	/** Time since he last saw the player. */
	float LostTime;
	float ThrowTime;

private:
	void Throw();
};

/** Runs straight at the player while nothing is between them. */
class FInterceptTask : public FSosedTask
{
public:
	FInterceptTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

private:
	bool IsWayFree() const;
};

/** Waits at the ambush point of the level. */
class FAmbushTask : public FSosedTask
{
public:
	FAmbushTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
};

/** Visits places of the trap manager, one after another. */
class FVisitTask : public FSosedTask
{
public:
	FVisitTask(ASosed* InSosed, const TCHAR* InName);

	/** 0 = walks, 1 = looks around or checks a hiding place. */
	int32 State;

protected:
	/** Goes to the first place of the list. */
	void GoNext(TArray<FTrapPlace*>& List);
};

/** Something was changed: checks the surroundings. */
class FReactionTask : public FVisitTask
{
public:
	FReactionTask(ASosed* InSosed, AFlatActor* Item);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	ADoor* Door;
	AWindow* Window;
	TArray<FTrapPlace*> Places;

	/** The other side of the door or window. */
	FVector OtherSide;
	float OtherYaw;
	bool bOtherSide;
};

/** Walks to every place without a window, the most visited one first. */
class FPerambulationTask : public FVisitTask
{
public:
	FPerambulationTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	TArray<FTrapPlace*> Places;
};

/** Checks two to four groups of places, the least visited first. */
class FPatrulTask : public FVisitTask
{
public:
	FPatrulTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	TArray<FTrapPlace*> Places;
	TArray<FTrapPlace*> Group;
	int32 GroupCount;
	int32 MaxGroups;

private:
	void PickGroup();
};

// ---------------------------------------------------------------- What he does all day

/** Eats an apple. */
class FAppleTask : public FSosedTask
{
public:
	FAppleTask(ASosed* InSosed);
	virtual ~FAppleTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* Table;
	AFlatActor* Chair;
	AFlatActor* Apple;
};

/** Makes toast and eats it. */
class FTostTask : public FSosedTask
{
public:
	FTostTask(ASosed* InSosed);
	virtual ~FTostTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* Table;
	AFlatActor* Toaster;
	AFlatActor* Chair;
	TWeakObjectPtr<AFlatActor> Bread;

	/** The loaf of bread; holds the class of a slice. */
	ASimple* Loaf;

private:
	void RemoveBread();
};

/** Sits on a bed for ten seconds. */
class FRelaxationTask : public FSosedTask
{
public:
	FRelaxationTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* Bed;
	float Time;
};

class FSleepTask : public FSosedTask
{
public:
	FSleepTask(ASosed* InSosed);
	virtual ~FSleepTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* Bed;
};

/** Takes a bath. */
class FWashBodyTask : public FSosedTask
{
public:
	FWashBodyTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* Bath;
};

/** Listens to the radio. */
class FRadioTask : public FSosedTask
{
public:
	FRadioTask(ASosed* InSosed);
	virtual ~FRadioTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	ARadio* Radio;
	AFlatActor* Chair;
	float Time;
};

/** Waters the flowers. */
class FFlowersTask : public FSosedTask
{
public:
	FFlowersTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* WateringCan;
	TArray<AFlatActor*> Flowers;
};

/** Mops the floor. */
class FFloorTask : public FSosedTask
{
public:
	FFloorTask(ASosed* InSosed);
	virtual ~FFloorTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	AFlatActor* Bucket;
	AFlatActor* Mop;
	FVector Location;
	int32 MovesLeft;
	int32 bMopped;
};

/** Watches TV on the bed in front of it. */
class FBedTask : public FSosedTask
{
public:
	FBedTask(ASosed* InSosed);
	virtual ~FBedTask();
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	ATV* TV;
	AFlatActor* Bed;

	/** Time until the next of the three random animations. */
	float RandomTime;
	TArray<int32> RandomLeft;

	/** Always 0: he stands up when the three animations were played. */
	float SitTime;
};

/** Morning exercise. */
class FJerksTask : public FSosedTask
{
public:
	FJerksTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	float Time;
	FVector Location;
};

/** The first dream. He comes closer and attacks; if the player hides, he walks away and the dream ends. */
class FFindHumanInDreamTask : public FSosedTask
{
public:
	FFindHumanInDreamTask(ASosed* InSosed);
	virtual void Tick(float DeltaSeconds) override;
	virtual void Start() override;

	int32 State;
	float Time;
	int32 bAttacked;

	/** What the player had with him. Taken away at the start. */
	TArray<AFlatActor*> Items;
	AFlatActor* HandItem;
};
