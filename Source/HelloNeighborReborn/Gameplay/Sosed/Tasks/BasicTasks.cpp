// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Sosed/Sosed.h"

// ---------------------------------------------------------------- Animation

FAnimTask::FAnimTask(ASosed* InSosed, UAnimationAsset* InAnimation, int32 InLoops, bool bInResetAnimation)
	: FSosedTask(InSosed, TEXT("Anim"))
	, Loops(InLoops)
	, bResetAnimation(bInResetAnimation)
	, Animation(InAnimation)
{
}

FAnimTask::~FAnimTask()
{
	if (bResetAnimation)
	{
		Sosed->ResetAnimation();
	}
}

void FAnimTask::Start()
{
	Sosed->GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	Sosed->GetMesh()->PlayAnimation(Animation, false);
}

void FAnimTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!Sosed->GetMesh()->IsPlaying())
	{
		--Loops;
		if (Loops == 0)
		{
			Finish(true);
		}
		else
		{
			Sosed->GetMesh()->PlayAnimation(Animation, false);
		}
	}
}

// ---------------------------------------------------------------- Waiting

FWaitTask::FWaitTask(ASosed* InSosed, float InTime)
	: FSosedTask(InSosed, TEXT("Wait"))
	, Time(InTime)
{
}

void FWaitTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	Time -= DeltaSeconds;
	if (Time <= 0.0f)
	{
		Finish(true);
	}
}

FWaitChangeTask::FWaitChangeTask(ASosed* InSosed, AMechanic* InMechanic)
	: FSosedTask(InSosed, TEXT("WaitChange"))
	, Mechanic(InMechanic)
	, Stand(nullptr)
{
	bBefore.Add(Mechanic->State == MS_Backward || Mechanic->State == MS_AtStart);
}

FWaitChangeTask::FWaitChangeTask(ASosed* InSosed, AStand* InStand)
	: FSosedTask(InSosed, TEXT("WaitChange"))
	, Mechanic(nullptr)
	, Stand(InStand)
{
	for (int32 Part = 0; Part < Stand->NumParts(); ++Part)
	{
		bBefore.Add(Stand->PartState[Part] <= PS_Closed);
	}
}

void FWaitChangeTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (Mechanic)
	{
		if ((Mechanic->State == MS_AtStart && !bBefore[0]) || (Mechanic->State == MS_AtEnd && bBefore[0]))
		{
			Finish(true);
		}
	}
	else if (Stand)
	{
		// While he opens a cabinet this waits until the first door is open.
		// While he closes it the comparison is true at once, so the exe does not really wait there.
		for (int32 Part = 0; Part < bBefore.Num(); ++Part)
		{
			if (bBefore[Part] != (Stand->PartState[Part] == PS_Open))
			{
				Finish(true);
				return;
			}
		}
	}
}

// ---------------------------------------------------------------- Using things

FActionTask::FActionTask(ASosed* InSosed, AFlatActor* InTarget, AMechanic* InMechanic)
	: FSosedTask(InSosed, TEXT("Action"))
	, State(0)
	, Mechanic(InMechanic)
	, Target(InTarget)
{
}

void FActionTask::Start()
{
	Set(new FAnimTask(Sosed, Sosed->Animations.OpenDoor, 1, true));
	State = 0;
}

void FActionTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!IsCurrentDone())
	{
		return;
	}
	if (State == 0)
	{
		if (Mechanic)
		{
			Set(new FWaitChangeTask(Sosed, Mechanic));
			State = 1;
		}
		else
		{
			Finish(true);
		}
		if (UActionComponent* Action = Target->FindComponentByClass<UActionComponent>())
		{
			Action->Execute(Sosed, nullptr);
		}
	}
	else if (State == 1)
	{
		Finish(true);
	}
}

// ---------------------------------------------------------------- Looking around

FLookAroundTask::FLookAroundTask(ASosed* InSosed, const FVector& InLocation, float InTime)
	: FSosedTask(InSosed, TEXT("LookAround"))
	, State(0)
	, Time(InTime)
	, TurnTime(0.0f)
	, Location(InLocation)
{
}

FLookAroundTask::FLookAroundTask(ASosed* InSosed, float InTime)
	: FSosedTask(InSosed, TEXT("LookAround"))
	, State(0)
	, Time(InTime)
	, TurnTime(0.0f)
	, Location(InSosed->GetActorLocation())
{
}

FLookAroundTask::FLookAroundTask(ASosed* InSosed, AActor* InTarget, float InTime)
	: FSosedTask(InSosed, TEXT("LookAround"))
	, Target(InTarget)
	, State(0)
	, Time(InTime)
	, TurnTime(0.0f)
	, Location(FVector::ZeroVector)
{
}

FLookAroundTask::~FLookAroundTask()
{
	if (State == 1)
	{
		Sosed->PopHead();
		Sosed->ResetAnimation();
	}
}

void FLookAroundTask::Start()
{
	TurnTime = 0.0f;
	State = 0;
	if (Target.IsValid())
	{
		Set(new FMoveTask(Sosed, Target.Get()));
	}
	else
	{
		Set(new FMoveTask(Sosed, Location));
	}
}

void FLookAroundTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (State == 0)
	{
		if (IsCurrentDone())
		{
			if (!IsCurrentOk())
			{
				Finish(false);
				return;
			}
			State = 1;
			Sosed->HeadOverride.Add(Sosed->GetHeadRotation());
			Set(new FAnimTask(Sosed, Sosed->Animations.LookAround, -1, false));
		}
	}
	else if (State == 1)
	{
		Time -= DeltaSeconds;
		TurnTime -= DeltaSeconds;
		if (Time <= 0.0f)
		{
			Finish(true);
		}
		else if (TurnTime <= 0.0f)
		{
			TurnTime = 0.5f;
			Sosed->PopHead();
			Sosed->PushHeadYaw(FMath::FRand() * 360.0f);
		}
	}
}

// ---------------------------------------------------------------- Carrying

FRestoreTask::FRestoreTask(ASosed* InSosed, AFlatActor* InItem)
	: FSosedTask(InSosed, TEXT("Restore"))
	, State(0)
	, Item(InItem)
{
}

void FRestoreTask::Start()
{
	AFlatActor* Actor = Item.Get();
	if (!Actor)
	{
		Finish(false);
		return;
	}
	if (Sosed->IsHolding(Actor))
	{
		Set(new FMoveTask(Sosed, Actor->SavedLocation[0] + FVector(0.0f, 0.0f, 5.0f)));
		State = 1;
	}
	else
	{
		Set(new FMoveTask(Sosed, Actor));
		State = 0;
	}
}

void FRestoreTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	AFlatActor* Actor = Item.Get();
	if (!Actor)
	{
		Finish(false);
		return;
	}
	if (!IsCurrentDone())
	{
		return;
	}
	if (State == 0)
	{
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		bool bSame = true;
		Actor->HelperComponent->OnCompareState.Broadcast(0, bSame);
		if (bSame)
		{
			Finish(true);
			return;
		}
		Sosed->TakeInFirstHand(Actor);
		Set(new FMoveTask(Sosed, Actor->SavedLocation[0]));
		State = 1;
	}
	else if (State == 1)
	{
		const bool bOk = IsCurrentOk();
		Sosed->DropFirstHand(Actor);
		Sosed->DropSecondHand(Actor);
		if (bOk)
		{
			Actor->HelperComponent->OnLoadState.Broadcast(0, false);
		}
		Finish(bOk);
	}
}

FTakeTask::FTakeTask(ASosed* InSosed, AFlatActor* InItem, bool bInFirstHand)
	: FSosedTask(InSosed, TEXT("Take"))
	, State(0)
	, Item(InItem)
	, Stand(nullptr)
	, bFirstHand(bInFirstHand)
{
}

void FTakeTask::Start()
{
	AFlatActor* Actor = Item.Get();
	if (!Actor)
	{
		Finish(false);
		return;
	}
	for (AStand* Candidate : SosedSearch::GetActors<AStand>())
	{
		if (Candidate != Actor && Candidate->GetRootComponent()->Bounds.GetBox().Intersect(Actor->GetRootComponent()->Bounds.GetBox()))
		{
			Stand = Candidate;
			break;
		}
	}
	if (Stand)
	{
		Set(new FMoveTask(Sosed, Stand));
		State = 1;
	}
	else
	{
		Set(new FMoveTask(Sosed, Actor));
		State = 0;
	}
}

void FTakeTask::TakeItem()
{
	if (bFirstHand)
	{
		Sosed->TakeInFirstHand(Item.Get());
	}
	else
	{
		Sosed->TakeInSecondHand(Item.Get());
	}
}

void FTakeTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!Item.IsValid())
	{
		Finish(false);
		return;
	}
	if (!IsCurrentDone())
	{
		return;
	}
	if (State < 3 && !IsCurrentOk())
	{
		Finish(false);
		return;
	}
	if (State == 0)
	{
		TakeItem();
		Finish(true);
	}
	else if (State == 1)
	{
		for (int32 Part = 0; Part < Stand->NumParts(); ++Part)
		{
			if (Stand->PartState[Part] <= PS_Closed)
			{
				Stand->PartState[Part] = PS_Opening;
			}
		}
		Set(new FWaitChangeTask(Sosed, Stand));
		State = 2;
	}
	else if (State == 2)
	{
		TakeItem();
		for (int32 Part = 0; Part < Stand->NumParts(); ++Part)
		{
			if (Stand->PartState[Part] >= PS_Opening)
			{
				Stand->PartState[Part] = PS_Closing;
			}
		}
		Set(new FWaitChangeTask(Sosed, Stand));
		State = 3;
	}
	else if (State == 3)
	{
		Finish(true);
	}
}

// ---------------------------------------------------------------- Accidents

FMantrapTask::FMantrapTask(ASosed* InSosed, AMantrap* InMantrap)
	: FSosedTask(InSosed, TEXT("Mantrap"))
	, Mantrap(InMantrap)
{
}

void FMantrapTask::Start()
{
	Mantrap->Spring();
	Set(new FAnimTask(Sosed, Sosed->Animations.Mantrap, 1, true));
}

void FMantrapTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (IsCurrentDone())
	{
		Finish(true);
	}
}

FSlippingToBananaTask::FSlippingToBananaTask(ASosed* InSosed, int32 InState, float InDuration, AActor* InBanana)
	: FSosedTask(InSosed, TEXT("SlippingToBanana"))
	, State(InState)
	, Duration(InDuration)
	, Banana(InBanana)
{
}

void FSlippingToBananaTask::Start()
{
	Set(new FAnimTask(Sosed, State == 0 ? Sosed->Animations.SlipAndFall : Sosed->Animations.Slipping, 1, true));
}

void FSlippingToBananaTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!IsCurrentDone())
	{
		return;
	}
	if (State == 0 && FMath::Rand() % 2 != 0)
	{
		Set(new FAnimTask(Sosed, Sosed->Animations.Slipping, 1, true));
		State = 1;
	}
	else
	{
		Finish(true);
	}
}

// ---------------------------------------------------------------- Hiding places

FInsideCupboardTask::FInsideCupboardTask(ASosed* InSosed, AStand* InCupboard)
	: FSosedTask(InSosed, TEXT("InsideCupboard"))
	, State(0)
	, Cupboard(InCupboard)
{
}

FInsideCupboardTask::~FInsideCupboardTask()
{
	Sosed->ResetAnimation();
}

void FInsideCupboardTask::Start()
{
	Set(new FMoveTask(Sosed, Cupboard));
	State = 0;
}

void FInsideCupboardTask::CatchHuman()
{
	State = 2;
	AHuman* Human = AHuman::Get();
	const FBoxSphereBounds& Bounds = Sosed->GetCapsuleComponent()->Bounds;
	Human->Caught(FVector(Bounds.Origin.X, Bounds.Origin.Y, Bounds.Origin.Z + Bounds.BoxExtent.Z));
	Sosed->SetYaw(SosedSearch::GetYaw(Sosed->GetActorLocation(), Human->GetActorLocation()));
	Set(new FAnimTask(Sosed, Sosed->Animations.Choke, 1, false));
}

void FInsideCupboardTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	const AHuman* Human = AHuman::Get();
	if (State == 0)
	{
		if (!IsCurrentDone())
		{
			return;
		}
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		bool bOpened = false;
		for (int32 Part = 0; Part < Cupboard->NumParts(); ++Part)
		{
			if (Cupboard->PartState[Part] == PS_Closed)
			{
				Cupboard->PartState[Part] = PS_Opening;
				bOpened = true;
			}
		}
		if (bOpened)
		{
			if (Human && Human->Cupboard == Cupboard)
			{
				CatchHuman();
			}
			else
			{
				Finish(true);
			}
		}
		else
		{
			Set(new FAnimTask(Sosed, Sosed->Animations.OpenDoubleDoor, 1, false));
			State = 1;
		}
	}
	else if (State == 1)
	{
		for (int32 Part = 0; Part < Cupboard->NumParts(); ++Part)
		{
			if (Cupboard->PartState[Part] != PS_Open)
			{
				return;
			}
		}
		if (Human && Human->Cupboard == Cupboard)
		{
			CatchHuman();
		}
		else
		{
			Finish(true);
		}
	}
}

FUnderBedTask::FUnderBedTask(ASosed* InSosed, ABed* InBed)
	: FSosedTask(InSosed, TEXT("UnderBed"))
	, State(0)
	, Bed(InBed)
{
}

FUnderBedTask::~FUnderBedTask()
{
	Sosed->ResetAnimation();
}

void FUnderBedTask::Start()
{
	Set(new FMoveTask(Sosed, Bed));
	State = 0;
}

void FUnderBedTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!IsCurrentDone())
	{
		return;
	}
	if (State == 0)
	{
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.BedLookStart, 1, false));
		State = 1;
	}
	else if (State == 1)
	{
		AHuman* Human = AHuman::Get();
		if (Human && Human->Bed == Bed)
		{
			Set(new FAnimTask(Sosed, Sosed->Animations.BedLookTake, 1, false));
			State = 3;
			const FBoxSphereBounds& Bounds = Sosed->GetCapsuleComponent()->Bounds;
			Human->Caught(FVector(Bounds.Origin.X, Bounds.Origin.Y, Bounds.Origin.Z - Bounds.BoxExtent.Z + 20.0f));
			Sosed->SetYaw(SosedSearch::GetYaw(Sosed->GetActorLocation(), Human->GetActorLocation()));
		}
		else
		{
			Set(new FAnimTask(Sosed, Sosed->Animations.BedLook, 1, false));
			State = 2;
		}
	}
	else if (State == 2)
	{
		Finish(true);
	}
}
