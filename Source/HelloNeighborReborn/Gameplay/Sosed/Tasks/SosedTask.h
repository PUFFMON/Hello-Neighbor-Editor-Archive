// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Containers/List.h"

class AFlatActor;
class ASosed;
class FSosedTask;
struct FSound;

/** A task that was given to another task before that one was started. */
struct FDeferredTask
{
	FSosedTask* Task;
	bool bPush;
};

/**
 * One thing the neighbour does. A task can give itself smaller tasks: only the one on top of the stack runs.
 * The neighbour has one root task ("BaseBehavior"); on it runs Idle, Hunt or Attack.
 *
 * The class names are not the original ones, but the name texts ("Hunt", "Idle", "bed"...) are from the exe.
 */
class FSosedTask
{
public:
	FSosedTask(ASosed* InSosed, const TCHAR* InName);
	virtual ~FSosedTask();

	virtual void Tick(float DeltaSeconds);

	/** These return true if the task dealt with it. The neighbour asks from the root to the top. */
	virtual bool HearSound(const FSound& Sound, const FVector& Location, AActor* Source) { return false; }
	virtual bool SeeItem(AFlatActor* Item) { return false; }

	/** 1 = Idle, 3 = Attack, 0 = look at the next task. */
	virtual int32 GetType() const { return 0; }

	/** Can the task be dropped right now? Not during a jump, for example. */
	virtual bool CanLeave() const;

	virtual void Start() {}

	/** Replaces the running task. Waits for the end of a task that can not be left. */
	FSosedTask* Set(FSosedTask* Task);

	/** Puts a task on top; the one below goes on afterwards. Refused (nullptr) if a task is waiting already. */
	FSosedTask* Push(FSosedTask* Task);

	/** Deletes everything, running or not, and starts this task. */
	FSosedTask* ClearAndSet(FSosedTask* Task);

	/** Type of this task or of the first one above that has a type. */
	int32 FindType() const;

	/** The waiting task, or the one on top. */
	FSosedTask* Current() const;

	ASosed* Sosed;

protected:
	bool IsCurrentDone() const;
	bool IsCurrentOk() const;
	void Finish(bool bOk);

	/** Finished, not started, or it says that it can be left. */
	bool IsLeavable() const;

private:
	void PopTask();
	void StartDeferred();

public:
	TDoubleLinkedList<FSosedTask*> Stack;
	TDoubleLinkedList<FDeferredTask> Deferred;
	FSosedTask* Pending;
	bool bFinished;
	FString Name;

	/** Taken off the stack when finished. */
	bool bAutoRemove;
	bool bStarted;
	bool bSuccess;
};
