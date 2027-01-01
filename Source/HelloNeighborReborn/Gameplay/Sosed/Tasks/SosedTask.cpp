// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/SosedTask.h"

FSosedTask::FSosedTask(ASosed* InSosed, const TCHAR* InName)
	: Sosed(InSosed)
	, Pending(nullptr)
	, bFinished(false)
	, Name(InName)
	, bAutoRemove(false)
	, bStarted(false)
	, bSuccess(false)
{
}

FSosedTask::~FSosedTask()
{
	delete Pending;
	Pending = nullptr;
	while (Stack.Num() > 0)
	{
		PopTask();
	}
	for (const FDeferredTask& Task : Deferred)
	{
		delete Task.Task;
	}
}

FSosedTask* FSosedTask::Current() const
{
	if (Pending)
	{
		return Pending;
	}
	return Stack.Num() > 0 ? Stack.GetTail()->GetValue() : nullptr;
}

bool FSosedTask::IsCurrentDone() const
{
	const FSosedTask* Task = Current();
	return Task && Task->bFinished;
}

bool FSosedTask::IsCurrentOk() const
{
	const FSosedTask* Task = Current();
	return Task && Task->bSuccess;
}

void FSosedTask::Finish(bool bOk)
{
	bSuccess = bOk;
	bFinished = true;
}

bool FSosedTask::IsLeavable() const
{
	return bFinished || CanLeave() || !bStarted;
}

bool FSosedTask::CanLeave() const
{
	const FSosedTask* Task = Current();
	return !Task || Task->IsLeavable();
}

void FSosedTask::PopTask()
{
	TDoubleLinkedList<FSosedTask*>::TDoubleLinkedListNode* Node = Stack.GetTail();
	FSosedTask* Task = Node->GetValue();
	Stack.RemoveNode(Node);
	delete Task;
}

FSosedTask* FSosedTask::Set(FSosedTask* Task)
{
	if (Pending)
	{
		delete Pending;
		Pending = Task;
		return Task;
	}

	while (Stack.Num() > 0 && Stack.GetTail()->GetValue()->IsLeavable())
	{
		PopTask();
	}

	if (!Task)
	{
		return nullptr;
	}
	if (Stack.Num() > 0)
	{
		Pending = Task;
	}
	else if (!bStarted)
	{
		FDeferredTask Later;
		Later.Task = Task;
		Later.bPush = false;
		Deferred.AddTail(Later);
	}
	else
	{
		Stack.AddTail(Task);
		Task->bStarted = true;
		Task->Start();
	}
	return Task;
}

FSosedTask* FSosedTask::Push(FSosedTask* Task)
{
	if (Pending)
	{
		delete Task;
		return nullptr;
	}
	if (bStarted)
	{
		Stack.AddTail(Task);
		Task->bStarted = true;
		Task->Start();
	}
	else
	{
		FDeferredTask Later;
		Later.Task = Task;
		Later.bPush = true;
		Deferred.AddTail(Later);
	}
	return Task;
}

FSosedTask* FSosedTask::ClearAndSet(FSosedTask* Task)
{
	delete Pending;
	Pending = nullptr;
	while (Stack.Num() > 0)
	{
		PopTask();
	}
	Stack.AddTail(Task);
	Task->bStarted = true;
	Task->Start();
	return Task;
}

void FSosedTask::StartDeferred()
{
	bStarted = true;
	Start();
	while (Deferred.Num() > 0)
	{
		const FDeferredTask Later = Deferred.GetHead()->GetValue();
		if (Later.bPush)
		{
			Push(Later.Task);
		}
		else
		{
			Set(Later.Task);
		}
		Deferred.RemoveNode(Deferred.GetHead());
	}
}

void FSosedTask::Tick(float DeltaSeconds)
{
	if (bFinished)
	{
		return;
	}

	if (Pending)
	{
		while (Stack.Num() > 0)
		{
			FSosedTask* Top = Stack.GetTail()->GetValue();
			if (!Top->IsLeavable())
			{
				Top->Tick(DeltaSeconds);
				return;
			}
			PopTask();
		}
		Stack.AddTail(Pending);
		Pending->StartDeferred();
		Pending = nullptr;
		return;
	}

	if (Stack.Num() > 0)
	{
		FSosedTask* Top = Stack.GetTail()->GetValue();
		if (!Top->bFinished)
		{
			Top->Tick(DeltaSeconds);
		}
		else if (Top->bAutoRemove)
		{
			PopTask();
		}
	}
}

int32 FSosedTask::FindType() const
{
	int32 Type = GetType();
	for (TDoubleLinkedList<FSosedTask*>::TDoubleLinkedListNode* Node = Stack.GetHead(); Node && Type == 0; Node = Node->GetNextNode())
	{
		Type = Node->GetValue()->GetType();
	}
	return Type;
}
