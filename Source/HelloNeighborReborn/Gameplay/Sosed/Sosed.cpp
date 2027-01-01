// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/SosedAIController.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/BehaviourTasks.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/World/LogicVolume.h"
#include "HelloNeighborRebornGameMode.h"
#include "Landscape.h"

ASosed::ASosed()
{
	Head.Distance = 4000.0f;
	Head.AngleWidth = 120.0f;
	Head.AngleHeight = 90.0f;
	Head.DeltaLocation.Z = 80.0f;
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Sosed"));
	AIControllerClass = ASosedAIController::StaticClass();

	RootTask = new FSosedTask(this, TEXT("BaseBehavior"));
}

ASosed* ASosed::Get()
{
	return FindFirstActor<ASosed>();
}

void ASosed::BeginPlay()
{
	Super::BeginPlay();

	Sight = SS_NotSeen;
	FirstHand = nullptr;
	SecondHand = nullptr;
	Human = AHuman::Get();
	Suspicion = 0.0f;
	RootTask->bStarted = true;
	RootTask->ClearAndSet(new FIdleTask(this));
	MoveToStart();

	if (AHelloNeighborRebornGameMode* GameMode = Cast<AHelloNeighborRebornGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GameMode->OnResetRound.AddUObject(this, &ASosed::ResetRound);
	}
}

void ASosed::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	delete RootTask;
	RootTask = nullptr;
	Super::EndPlay(EndPlayReason);
}

void ASosed::MoveToStart()
{
	if (const APoint* Start = SosedSearch::GetRandomPoint(EPointType::PT_SosedStart))
	{
		SetActorLocation(Start->GetActorLocation() + FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	}
	StuckCount = 0;
}

void ASosed::ResetRound()
{
	if (!RootTask)
	{
		return;
	}
	MoveToStart();
	ResetAnimation();
	DropFirstHand();
	DropSecondHand();
	Sight = SS_NotSeen;
	RootTask->ClearAndSet(new FIdleTask(this));
	Suspicion = 0.0f;
	Memories.Empty();
	TouchedItems.Empty();
	DoorsToClose.Empty();
}

template<class T>
static void RemoveOld(TDoubleLinkedList<T>& List, float OldestTime)
{
	typedef typename TDoubleLinkedList<T>::TDoubleLinkedListNode FNode;
	for (FNode* Node = List.GetHead(); Node;)
	{
		FNode* const Next = Node->GetNextNode();
		if (Node->GetValue().Time < OldestTime)
		{
			List.RemoveNode(Node);
		}
		Node = Next;
	}
}

void ASosed::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!RootTask)
	{
		return;
	}

	StepTime += DeltaSeconds;
	RemoveOld(Memories, GetWorld()->GetTimeSeconds() - 60.0f);
	RemoveOld(TouchedItems, GetWorld()->GetTimeSeconds() - 5.0f);

	for (int32 Index = 0; Index < DoorsToClose.Num(); ++Index)
	{
		FDoorToClose& Entry = DoorsToClose[Index];
		const float Distance = (GetActorLocation() - Entry.Door->GetCenterPoint()).Size2D();
		if (Entry.bMovingAway && Distance > 100.0f)
		{
			ADoor* Door = Entry.Door;
			for (int32 Part = 0; Part < Door->NumParts(); ++Part)
			{
				if (Door->PartState[Part] == DS_Open)
				{
					Door->ActionComponent->Execute(this, Door->GetPart(Part));
				}
			}
			DoorsToClose.RemoveAt(Index--);
		}
		else if (!Entry.bMovingAway)
		{
			Entry.bMovingAway = Distance > Entry.Distance;
			Entry.Distance = Distance;
		}
	}

	RootTask->Tick(DeltaSeconds);
	if (!RootTask->Current())
	{
		// Only if he has nothing to do at all. Looks like a leftover of the developers: he walks to the first point light.
		for (const APointLight* Light : SosedSearch::GetActors<APointLight>())
		{
			RootTask->Push(new FMoveTask(this, Light->GetActorLocation()))->bAutoRemove = true;
			break;
		}
	}

	UpdateSight(DeltaSeconds);

	StuckTime += DeltaSeconds;
	if (StuckTime > 0.5f)
	{
		StuckTime = 0.0f;
		if (StuckCount > 0)
		{
			--StuckCount;
		}
	}
}

// ---------------------------------------------------------------- Seeing

void ASosed::UpdateSight(float DeltaSeconds)
{
	const float Visibility = GetHumanVisibility(false);
	if (Sight == SS_NotSeen)
	{
		if (Visibility > 0.64f)
		{
			Sight = SS_Seen;
		}
		else if (Visibility > 0.0f)
		{
			Sight = SS_Noticing;
			NoticeTime = 0.0f;
		}
	}
	else if (Visibility <= 0.0f)
	{
		Sight = SS_NotSeen;
	}
	else if (Sight == SS_Noticing)
	{
		NoticeTime += DeltaSeconds;
		if (NoticeTime > 1.0f || Visibility > 0.64f)
		{
			Sight = SS_Seen;
		}
	}
}

FVector ASosed::GetEyeLocation() const
{
	return GetActorLocation() + GetActorRotation().RotateVector(Head.DeltaLocation);
}

FRotator ASosed::GetHeadRotation() const
{
	return HeadOverride.Num() > 0 ? HeadOverride.Last() : GetActorRotation() + Head.DeltaRotation;
}

float ASosed::GetHumanVisibility(bool bAllAround) const
{
	const AHuman* Player = AHuman::Get();
	if (!Player)
	{
		return 0.0f;
	}
	return Player->IsVisibleFrom(GetEyeLocation(), GetHeadRotation().Vector(), Head.Distance,
		bAllAround ? 2.0f * PI : FMath::DegreesToRadians(Head.AngleWidth),
		bAllAround ? 2.0f * PI : FMath::DegreesToRadians(Head.AngleHeight), const_cast<ASosed*>(this));
}

bool ASosed::CanSee(AFlatActor* Item) const
{
	if ((Item->FlatComponent->Mode != EFlatMode::FM_Free && Item->FlatComponent->Mode != EFlatMode::FM_Fixed)
		|| ALogicVolume::IsInside(EVolumeType::VT_NoVisible, Item->GetActorLocation()))
	{
		return false;
	}

	const FVector Eye = GetEyeLocation();
	const FVector Target = SosedSearch::GetCenter(Item);
	if (FVector::Dist(Eye, Target) >= Head.Distance)
	{
		return false;
	}
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Eye, Target, ECC_GameTraceChannel4, Params) && Hit.GetActor() != Item)
	{
		return false;
	}

	// The same cone as for the player, see AHuman::IsPointVisibleFrom
	const FVector Direction = GetHeadRotation().Vector();
	const FVector ToItem = (Target - Eye).GetSafeNormal();
	const FVector Right = FVector::CrossProduct(Direction, FVector::UpVector).GetSafeNormal();
	const float AngleHeight = FMath::DegreesToRadians(Head.AngleHeight);
	const float CosWidth = FVector::DotProduct(Direction, ToItem);
	const float CosHeight = FVector::DotProduct(Direction, ToItem - Right * FVector::DotProduct(Right, ToItem));
	if (CosWidth <= 0.0f || FMath::Acos(CosWidth) > FMath::DegreesToRadians(Head.AngleWidth) * 0.5f)
	{
		return false;
	}
	return !((AngleHeight < PI && CosHeight <= 0.0f) || FMath::Acos(CosHeight) > AngleHeight * 0.5f);
}

void ASosed::PushHeadYaw(float Yaw)
{
	HeadOverride.Add(FRotator(Head.DeltaRotation.Pitch, Yaw, Head.DeltaRotation.Roll));
}

void ASosed::PopHead()
{
	if (HeadOverride.Num() > 0)
	{
		HeadOverride.RemoveAt(HeadOverride.Num() - 1);
	}
}

// ---------------------------------------------------------------- Told by others

void ASosed::HearSound(const FSound& Sound, const FVector& Location, AActor* Source)
{
	for (FSosedTask* Task = RootTask; Task && !Task->HearSound(Sound, Location, Source); Task = Task->Current())
	{
	}
}

void ASosed::SeeItem(AFlatActor* Item)
{
	for (FSosedTask* Task = RootTask; Task && !Task->SeeItem(Item); Task = Task->Current())
	{
	}
}

bool ASosed::IsHunting() const
{
	return RootTask && RootTask->FindType() == 3;
}

void ASosed::StepInTrap(AMantrap* Mantrap)
{
	if (RootTask)
	{
		if (FSosedTask* Task = RootTask->Push(new FMantrapTask(this, Mantrap)))
		{
			Task->bAutoRemove = true;
		}
	}
}

void ASosed::SlipOnBanana(float Duration, AActor* Banana)
{
	if (RootTask)
	{
		if (FSosedTask* Task = RootTask->Push(new FSlippingToBananaTask(this, 1, Duration, Banana)))
		{
			Task->bAutoRemove = true;
		}
	}
}

// ---------------------------------------------------------------- Body

void ASosed::SetYaw(float Yaw)
{
	FRotator Rotation = GetActorRotation();
	Rotation.Yaw = Yaw;
	SetActorRotation(Rotation);
}

void ASosed::ResetAnimation()
{
	GetMesh()->SetAnimInstanceClass(Animations.BaseBlueprintClass);
	GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	GetMesh()->InitializeAnimScriptInstance(true);
}

FVector ASosed::GetSpeed()
{
	return GetVelocity();
}

void ASosed::OnAnimationStep()
{
	if (StepTime <= 0.1f)
	{
		return;
	}
	StepTime = 0.0f;

	// No sound on the landscape outside
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	FHitResult Hit;
	const FVector Feet = GetActorLocation() - FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 1.1f);
	if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Feet, ECC_PhysicsBody, Params)
		&& Hit.GetActor() && !Hit.GetActor()->IsA(ALandscape::StaticClass()))
	{
		UGameplayStatics::PlaySoundAtLocation(this, StepSound, GetActorLocation());
	}
}

static void TakeInHand(ASosed* Sosed, AFlatActor* Item)
{
	Item->FlatComponent->SetMode(EFlatMode::FM_HandleSosed);
	Item->AttachRootComponentTo(Sosed->GetMesh(), FName(*Item->FlatComponent->Handle.SosedSocket), EAttachLocation::SnapToTarget, false);
}

void ASosed::TakeInFirstHand(AFlatActor* Item)
{
	if (FirstHand.IsValid())
	{
		DropFirstHand(Item);
	}
	FirstHand = Item;
	TakeInHand(this, Item);
}

void ASosed::TakeInSecondHand(AFlatActor* Item)
{
	if (SecondHand.IsValid())
	{
		// The exe really looks at the first hand here
		DropFirstHand(Item);
	}
	SecondHand = Item;
	TakeInHand(this, Item);
}

static bool DropFromHand(ASosed* Sosed, TWeakObjectPtr<AFlatActor>& Hand, const AFlatActor* Item)
{
	AFlatActor* Held = Hand.Get();
	if (!Held || (Item && Item != Held))
	{
		return false;
	}
	Sosed->AddTouched(Held);
	Held->DetachRootComponentFromParent(true);
	Held->FlatComponent->SetMode(EFlatMode::FM_Free);
	Hand = nullptr;
	return true;
}

bool ASosed::DropFirstHand(AFlatActor* Item)
{
	return DropFromHand(this, FirstHand, Item);
}

bool ASosed::DropSecondHand(AFlatActor* Item)
{
	return DropFromHand(this, SecondHand, Item);
}

bool ASosed::IsHolding(const AFlatActor* Item) const
{
	return Item && (FirstHand.Get() == Item || SecondHand.Get() == Item);
}

// ---------------------------------------------------------------- Memory

void ASosed::AddTouched(AFlatActor* Item)
{
	FTouchedItem Touched;
	Touched.Item = Item;
	Touched.Time = GetWorld()->GetTimeSeconds();
	TouchedItems.AddTail(Touched);
}

bool ASosed::WasTouched(const AFlatActor* Item) const
{
	for (const FTouchedItem& Touched : TouchedItems)
	{
		if (Touched.Item.Get() == Item)
		{
			return true;
		}
	}
	return false;
}

void ASosed::RememberSound(const FSound& Sound, const FVector& Location)
{
	FSosedMemory Memory;
	Memory.Item = nullptr;
	Memory.Sound = Sound;
	Memory.Location = Location;
	Memory.Time = GetWorld()->GetTimeSeconds();
	Memories.AddTail(Memory);
}

void ASosed::RememberItem(const AFlatActor* Item)
{
	FSosedMemory Memory;
	Memory.Item = Item;
	Memory.Location = Item->GetActorLocation();
	Memory.Time = GetWorld()->GetTimeSeconds();
	Memories.AddTail(Memory);
}

bool ASosed::KnowsSound(const FSound& Sound) const
{
	for (const FSosedMemory& Memory : Memories)
	{
		if (!Memory.Item && Memory.Sound.Sound == Sound.Sound && Memory.Sound.Category == Sound.Category)
		{
			return true;
		}
	}
	return false;
}

bool ASosed::KnowsItem(const AFlatActor* Item) const
{
	for (const FSosedMemory& Memory : Memories)
	{
		if (Memory.Item == Item && FVector::Dist(Memory.Location, Item->GetActorLocation()) < 100.0f)
		{
			return true;
		}
	}
	return false;
}

void ASosed::AddDoorToClose(ADoor* Door)
{
	FDoorToClose Entry;
	Entry.Door = Door;
	Entry.bMovingAway = false;
	Entry.Distance = (GetActorLocation() - Door->GetCenterPoint()).Size2D();
	Entry.Unknown_10 = 0;
	DoorsToClose.Add(Entry);
}
