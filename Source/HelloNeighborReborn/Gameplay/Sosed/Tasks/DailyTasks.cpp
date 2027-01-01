// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

// What the neighbour does all day. Every task looks for items by their tags, so they only work in a level that has them.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/BehaviourTasks.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Objects/Simple.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Sosed/Sosed.h"

static AChair* GetNearestChair(const AActor* Actor)
{
	return SosedSearch::GetNearest(SosedSearch::GetUsable<AChair>(TEXT("")), Actor->GetActorLocation());
}

// ---------------------------------------------------------------- Apple

FAppleTask::FAppleTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Apple"))
	, State(0)
	, Table(nullptr)
	, Chair(nullptr)
	, Apple(nullptr)
{
}

FAppleTask::~FAppleTask()
{
	Sosed->ResetAnimation();
}

void FAppleTask::Start()
{
	Apple = SosedSearch::GetRandomItem(TEXT("apple"));
	if (Apple)
	{
		Table = SosedSearch::GetNearestItem(TEXT("table"), Apple->GetActorLocation());
		Chair = GetNearestChair(Apple);
	}
	if (!Apple || !Table || !Chair)
	{
		Finish(false);
		return;
	}
	Set(new FTakeTask(Sosed, Apple, true));
	State = 0;
}

void FAppleTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	switch (State)
	{
	case 0:
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		Set(new FRestoreTask(Sosed, Chair));
		State = 1;
		break;

	case 1:
		if (!IsCurrentOk())
		{
			Sosed->DropFirstHand();
			Finish(false);
			return;
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.Sitdown, 1, false));
		State = 2;
		break;

	case 2:
		Set(new FWaitTask(Sosed, 1.0f));
		State = 3;
		break;

	case 3:
		Sosed->DropFirstHand(Apple);
		Apple->FlatComponent->SetMode(EFlatMode::FM_Delete);
		Set(new FWaitTask(Sosed, 1.0f));
		State = 4;
		break;

	case 4:
		Finish(true);
		break;
	}
}

// ---------------------------------------------------------------- Toast

FTostTask::FTostTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Tost"))
	, State(0)
	, Table(nullptr)
	, Toaster(nullptr)
	, Chair(nullptr)
	, Loaf(nullptr)
{
}

FTostTask::~FTostTask()
{
	Sosed->ResetAnimation();
}

void FTostTask::Start()
{
	Toaster = SosedSearch::GetRandomItem(TEXT("toaster"));
	if (Toaster)
	{
		Table = SosedSearch::GetNearestItem(TEXT("table"), Toaster->GetActorLocation());
		Chair = GetNearestChair(Toaster);
		Loaf = SosedSearch::GetNearest(SosedSearch::GetUsable<ASimple>(TEXT("bread")), Toaster->GetActorLocation());
	}
	if (!Table || !Toaster || !Chair || !Loaf)
	{
		Finish(false);
		return;
	}
	Set(new FMoveTask(Sosed, Loaf));
	State = 0;
}

void FTostTask::RemoveBread()
{
	if (Bread.IsValid())
	{
		Sosed->DropFirstHand(Bread.Get());
		Bread->Destroy();
	}
}

void FTostTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	switch (State)
	{
	case 0:
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		Bread = Loaf->Class ? Sosed->GetWorld()->SpawnActor<AFlatActor>(Loaf->Class) : nullptr;
		if (!Bread.IsValid())
		{
			Finish(false);
			return;
		}
		Sosed->TakeInFirstHand(Bread.Get());
		Set(new FMoveTask(Sosed, Toaster));
		State = 1;
		break;

	case 1:
		if (!IsCurrentOk())
		{
			RemoveBread();
			Finish(false);
			return;
		}
		Set(new FWaitTask(Sosed, 10.0f));
		State = 2;
		break;

	case 2:
		Set(new FRestoreTask(Sosed, Chair));
		State = 3;
		break;

	case 3:
		if (!IsCurrentOk())
		{
			RemoveBread();
			Finish(false);
			return;
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.Sitdown, 1, false));
		State = 4;
		break;

	case 4:
		Set(new FWaitTask(Sosed, 2.5f));
		State = 5;
		break;

	case 5:
		RemoveBread();
		Set(new FWaitTask(Sosed, 2.5f));
		State = 6;
		break;

	case 6:
		Finish(true);
		break;
	}
}

// ---------------------------------------------------------------- Resting

FRelaxationTask::FRelaxationTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Relaxation"))
	, State(0)
	, Bed(nullptr)
	, Time(10.0f)
{
}

void FRelaxationTask::Start()
{
	Bed = SosedSearch::GetRandomItem(TEXT("bed"));
	if (!Bed)
	{
		Finish(false);
		return;
	}
	Set(new FMoveTask(Sosed, Bed));
	State = 0;
}

void FRelaxationTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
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
		Set(new FAnimTask(Sosed, Sosed->Animations.Sitdown, 1, false));
		State = 1;
	}
	else if (State == 1)
	{
		Set(new FWaitTask(Sosed, Time));
		State = 2;
	}
	else
	{
		Sosed->ResetAnimation();
		Finish(true);
	}
}

FSleepTask::FSleepTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Sleep"))
	, State(0)
	, Bed(nullptr)
{
}

FSleepTask::~FSleepTask()
{
	Sosed->ResetAnimation();
}

void FSleepTask::Start()
{
	Bed = SosedSearch::GetRandomItem(TEXT("bed"));
	if (!Bed)
	{
		Finish(false);
		return;
	}
	Set(new FMoveTask(Sosed, Bed));
	State = 0;
}

void FSleepTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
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
		Set(new FAnimTask(Sosed, Sosed->Animations.BedStart, 1, false));
		State = 1;
	}
	else if (State == 1)
	{
		Set(new FWaitTask(Sosed, 10.0f));
		State = 2;
	}
	else if (State == 2)
	{
		Set(new FAnimTask(Sosed, Sosed->Animations.BedEnd, 1, false));
		State = 3;
	}
	else
	{
		Finish(true);
	}
}

// ---------------------------------------------------------------- Bath

FWashBodyTask::FWashBodyTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("WashBody"))
	, State(0)
	, Bath(nullptr)
{
}

void FWashBodyTask::Start()
{
	Bath = SosedSearch::GetRandomItem(TEXT("bath"));
	if (!Bath)
	{
		Finish(false);
		return;
	}
	Set(new FMoveTask(Sosed, Bath));
	State = 0;
}

void FWashBodyTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	if (State == 0 && !IsCurrentOk())
	{
		Finish(false);
		return;
	}

	UAnimationAsset* const Steps[5] = { Sosed->Animations.BathOpen, Sosed->Animations.BathIn, Sosed->Animations.BathWash, Sosed->Animations.BathOut, Sosed->Animations.BathOpen };
	if (State < 5)
	{
		Set(new FAnimTask(Sosed, Steps[State], 1, State == 4));
		++State;
	}
	else
	{
		Finish(true);
	}
}

// ---------------------------------------------------------------- Radio

FRadioTask::FRadioTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Radio"))
	, State(0)
	, Radio(nullptr)
	, Chair(nullptr)
	, Time(10.0f)
{
}

FRadioTask::~FRadioTask()
{
	Sosed->ResetAnimation();
}

void FRadioTask::Start()
{
	Radio = SosedSearch::GetRandomActor<ARadio>();
	Chair = Radio ? GetNearestChair(Radio) : nullptr;
	if (!Radio || !Chair)
	{
		Finish(false);
		return;
	}
	if (Radio->InteractiveComponent->bInteract)
	{
		Set(new FRestoreTask(Sosed, Chair));
		State = 0;
	}
	else
	{
		Set(new FMoveTask(Sosed, Radio));
		State = 1;
	}
}

void FRadioTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	switch (State)
	{
	case 1:
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		Radio->InteractiveComponent->SetInteract(Sosed, true);
		Set(new FRestoreTask(Sosed, Chair));
		State = 0;
		break;

	case 0:
		if (IsCurrentOk())
		{
			Set(new FAnimTask(Sosed, Sosed->Animations.Sitdown, 1, false));
			State = 2;
		}
		else
		{
			Set(new FMoveTask(Sosed, Radio));
			State = 4;
		}
		break;

	case 2:
		Set(new FWaitTask(Sosed, Time));
		State = 3;
		break;

	case 3:
		Set(new FMoveTask(Sosed, Radio));
		State = 4;
		break;

	case 4:
		if (IsCurrentOk())
		{
			Radio->InteractiveComponent->SetInteract(Sosed, false);
			Finish(true);
		}
		else
		{
			Finish(false);
		}
		break;
	}
}

// ---------------------------------------------------------------- Flowers

FFlowersTask::FFlowersTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Flowers"))
	, State(0)
	, WateringCan(nullptr)
{
}

void FFlowersTask::Start()
{
	// "bailer" is the tag in the exe
	WateringCan = SosedSearch::GetNearestItem(TEXT("bailer"), Sosed->GetActorLocation());

	TArray<AFlatActor*> All;
	for (AFlatActor* Item : SosedSearch::GetActors<AFlatActor>())
	{
		if (Item->ActorHasTag(TEXT("flower")))
		{
			All.Add(Item);
		}
	}
	if (!WateringCan || All.Num() == 0)
	{
		Finish(false);
		return;
	}

	// One flower and everything next to it. He starts with the last of the list.
	AFlatActor* First = All[FMath::Rand() % All.Num()];
	for (AFlatActor* Item : All)
	{
		if (Item != First && FVector::Dist(Item->GetActorLocation(), First->GetActorLocation()) < 120.0f)
		{
			Flowers.Add(Item);
		}
	}
	Flowers.Add(First);
	Set(new FTakeTask(Sosed, WateringCan, true));
	State = 0;
}

void FFlowersTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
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
		Set(new FMoveTask(Sosed, Flowers.Last()));
		State = 1;
	}
	else if (State == 1 && IsCurrentOk())
	{
		Set(new FAnimTask(Sosed, Sosed->Animations.PourFlowers, 1, true));
		Flowers.RemoveAt(Flowers.Num() - 1);
		State = 2;
	}
	else if (State == 2 && Flowers.Num() > 0)
	{
		Set(new FMoveTask(Sosed, Flowers.Last()));
		State = 1;
	}
	else if (State == 1 || State == 2)
	{
		Set(new FRestoreTask(Sosed, WateringCan));
		State = 3;
	}
	else
	{
		Finish(true);
	}
}

// ---------------------------------------------------------------- Floor

FFloorTask::FFloorTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Floor"))
	, State(0)
	, Bucket(nullptr)
	, Mop(nullptr)
	, Location(FVector::ZeroVector)
	, MovesLeft(0)
	, bMopped(0)
{
}

FFloorTask::~FFloorTask()
{
	Sosed->ResetAnimation();
}

void FFloorTask::Start()
{
	if (!Bucket || !Mop)
	{
		if (const APoint* Room = SosedSearch::GetRandomPoint(EPointType::PT_Room))
		{
			Location = Room->GetActorLocation();
			Bucket = SosedSearch::GetNearestItem(TEXT("bucket"), Location);
			Mop = SosedSearch::GetNearestItem(TEXT("mop"), Location);
		}
	}
	if (!Bucket || !Mop)
	{
		Finish(false);
		return;
	}
	Set(new FTakeTask(Sosed, Bucket, true));
	State = 0;
	bMopped = 0;
}

void FFloorTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished)
	{
		return;
	}
	if (State == 5)
	{
		// Pushes the mop forward
		Sosed->SetActorLocation(Sosed->GetActorLocation() + Sosed->GetActorRotation().Vector() * (46.0f * DeltaSeconds), true);
	}
	if (!IsCurrentDone())
	{
		return;
	}
	switch (State)
	{
	case 0:
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		Set(new FTakeTask(Sosed, Mop, false));
		State = 1;
		break;

	case 1:
		if (IsCurrentOk())
		{
			Set(new FMoveTask(Sosed, Location));
			State = 2;
		}
		else
		{
			Set(new FRestoreTask(Sosed, Bucket));
			State = 9;
		}
		break;

	case 2:
		Sosed->DropFirstHand(Bucket);
		Sosed->SetYaw(FMath::FRand() * 359.0f);
		Set(new FAnimTask(Sosed, Sosed->Animations.FloorStart, 1, false));
		MovesLeft = 3;
		State = 3;
		break;

	case 3:
		State = 6;
		break;

	case 6:
		Set(new FAnimTask(Sosed, Sosed->Animations.FloorAction, FMath::Rand() % 3 + 2, false));
		State = 4;
		break;

	case 4:
		Set(new FAnimTask(Sosed, Sosed->Animations.FloorMove, 1, false));
		State = 5;
		break;

	case 5:
		--MovesLeft;
		if (MovesLeft > 0)
		{
			State = 6;
		}
		else
		{
			bMopped = 1;
			Sosed->ResetAnimation();
			State = 7;
			Set(new FTakeTask(Sosed, Bucket, true));
		}
		break;

	case 7:
		if (!IsCurrentOk())
		{
			Finish(false);
			return;
		}
		Set(new FRestoreTask(Sosed, Mop));
		State = 8;
		break;

	case 8:
		Set(new FRestoreTask(Sosed, Bucket));
		State = 9;
		break;

	case 9:
		Finish(bMopped != 0);
		break;
	}
}

// ---------------------------------------------------------------- TV

FBedTask::FBedTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("bed"))
	, State(0)
	, TV(nullptr)
	, Bed(nullptr)
	, RandomTime(0.0f)
	, SitTime(0.0f)
{
	TV = SosedSearch::GetRandomActor<ATV>();
	if (TV)
	{
		Bed = SosedSearch::GetNearestItem(TEXT("bed"), TV->GetActorLocation());
	}
}

FBedTask::~FBedTask()
{
	Sosed->ResetAnimation();
}

void FBedTask::Start()
{
	const UElectricComponent* Electric = TV ? UElectricComponent::Find(TV) : nullptr;
	if (!Electric || !Bed)
	{
		// The exe has no check for this and would crash in a level without a TV
		Finish(false);
		return;
	}
	if (!Electric->bLocalElectricity)
	{
		Set(new FMoveTask(Sosed, TV));
		State = 0;
	}
	else if (Electric->HasPower())
	{
		Set(new FMoveTask(Sosed, Bed));
		State = 2;
	}
	else
	{
		Finish(true);
	}
}

void FBedTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished)
	{
		return;
	}
	if (State == 4)
	{
		if (SitTime > 0.0f)
		{
			SitTime -= DeltaSeconds;
		}
		RandomTime -= DeltaSeconds;
		if (RandomTime <= 0.0f)
		{
			const int32 Index = FMath::Rand() % RandomLeft.Num();
			UAnimationAsset* const Animations[3] = { Sosed->Animations.TVRandom1, Sosed->Animations.TVRandom2, Sosed->Animations.TVRandom3 };
			Set(new FAnimTask(Sosed, Animations[RandomLeft[Index]], 1, false));
			State = 5;
			RandomLeft.RemoveAt(Index);
		}
		return;
	}
	if (!IsCurrentDone())
	{
		return;
	}

	UElectricComponent* Electric = UElectricComponent::Find(TV);
	switch (State)
	{
	case 0:
		if (!IsCurrentOk())
		{
			Finish(true);
			return;
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.TVStart, 1, true));
		State = 1;
		break;

	case 1:
		TV->ActionComponent->Execute(Sosed, TV->GetRootPrimitive());
		if (!Electric->IsPowered())
		{
			Finish(true);
			return;
		}
		Set(new FMoveTask(Sosed, Bed));
		State = 2;
		break;

	case 2:
		if (!IsCurrentOk())
		{
			Finish(true);
			return;
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.Sitdown, 1, false));
		State = 3;
		break;

	case 5:
		if (RandomLeft.Num() == 0 && SitTime <= 0.0f)
		{
			Set(new FAnimTask(Sosed, Sosed->Animations.Standup, 1, true));
			State = 6;
			return;
		}
		// No break: sits down for the next one

	case 3:
		if (RandomLeft.Num() == 0)
		{
			RandomLeft.Add(0);
			RandomLeft.Add(1);
			RandomLeft.Add(2);
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.TVSit, -1, false));
		State = 4;
		RandomTime = FMath::FRandRange(3.0f, 5.0f);
		break;

	case 6:
		Set(new FMoveTask(Sosed, TV));
		State = 7;
		break;

	case 7:
		if (!IsCurrentOk())
		{
			Finish(true);
			return;
		}
		Set(new FAnimTask(Sosed, Sosed->Animations.TVStart, 1, true));
		State = 8;
		break;

	case 8:
		Electric->bLocalElectricity = false;
		Electric->Update();
		Finish(true);
		break;
	}
}

// ---------------------------------------------------------------- Exercise

FJerksTask::FJerksTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Jerks"))
	, State(0)
	, Time(0.0f)
	, Location(FVector::ZeroVector)
{
	if (const APoint* Room = SosedSearch::GetRandomPoint(EPointType::PT_Room))
	{
		Location = Room->GetActorLocation();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ROOM POINT NOT FOUND"));
	}
}

void FJerksTask::Start()
{
	Set(new FMoveTask(Sosed, Location));
	State = 0;
}

void FJerksTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	Time -= DeltaSeconds;
	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	if (State == 1)
	{
		Set(new FAnimTask(Sosed, Sosed->Animations.Training2, 3, true));
		State = 2;
	}
	else if (State == 0 ? !IsCurrentOk() : Time <= 0.0f)
	{
		Finish(true);
	}
	else
	{
		Set(new FAnimTask(Sosed, Sosed->Animations.Training1, 1, true));
		State = 1;
	}
}
