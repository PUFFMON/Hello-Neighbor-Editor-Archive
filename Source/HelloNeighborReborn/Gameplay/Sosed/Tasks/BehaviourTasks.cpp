// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/BehaviourTasks.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Handset.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Tomato.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/Traps.h"
#include "Gameplay/World/LogicVolume.h"

static bool IsHumanHidden(const AHuman* Human)
{
	return ALogicVolume::IsInside(EVolumeType::VT_NoVisible, Human->GetActorLocation());
}

// How he checks a sound: an item that was switched on is switched back, otherwise he looks around there
static FSosedTask* NewSoundCheck(ASosed* Sosed, const FVector& Location, AFlatActor* Source)
{
	if (Source)
	{
		const UInteractiveComponent* Interactive = Source->GetInteractiveComponent();
		if (Interactive && Interactive->bInteract)
		{
			return new FRestoreTask(Sosed, Source);
		}
		return new FLookAroundTask(Sosed, Source, 5.0f);
	}
	return new FLookAroundTask(Sosed, Location, 5.0f);
}

// ---------------------------------------------------------------- Idle

FIdleTask::FIdleTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Idle"))
	, ListenTime(-1.0f)
{
}

void FIdleTask::Start()
{
	Sosed->GetCharacterMovement()->MaxWalkSpeed = 150.0f;
}

void FIdleTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!Current() || IsCurrentDone())
	{
		switch (FMath::Rand() % 10)
		{
		case 0: Set(new FAppleTask(Sosed)); break;
		case 1: Set(new FTostTask(Sosed)); break;
		case 2: Set(new FWashBodyTask(Sosed)); break;
		case 3: Set(new FSleepTask(Sosed)); break;
		case 4: Set(new FRelaxationTask(Sosed)); break;
		case 5: Set(new FFloorTask(Sosed)); break;
		case 6: Set(new FFlowersTask(Sosed)); break;
		case 7: Set(new FBedTask(Sosed)); break;
		case 8: Set(new FRadioTask(Sosed)); break;
		case 9: Set(new FJerksTask(Sosed)); break;
		}
	}

	bool bAttack = false;
	if (ListenTime > 0.0f)
	{
		ListenTime -= DeltaSeconds;
		bAttack = ListenTime <= 0.0f && Sosed->GetHumanVisibility(true) != 0.0f;
	}
	if (bAttack || Sosed->Sight == SS_Seen)
	{
		Sosed->RootTask->Set(new FAttackTask(Sosed));
	}
}

bool FIdleTask::HearSound(const FSound& Sound, const FVector& Location, AActor* Source)
{
	if (Sosed->GetHumanVisibility(true) > 0.0f)
	{
		Sosed->RootTask->Set(new FAttackTask(Sosed));
		return true;
	}

	ListenTime = 1.0f;
	if (Sosed->KnowsSound(Sound))
	{
		return true;
	}
	Sosed->RememberSound(Sound, Location);

	AFlatActor* Item = Cast<AFlatActor>(Source);
	if (Sound.Category == ESoundCategory::FSC_Loud)
	{
		Set(NewSoundCheck(Sosed, Location, Item));
	}
	else if (Sound.Category == ESoundCategory::FSC_Danger)
	{
		FSosedTask* Root = Sosed->RootTask;
		if (Item && Item->IsA<AHandset>())
		{
			Root->Current()->Set(new FLookAroundTask(Sosed, Item, 5.0f));
			return true;
		}
		// This task is deleted by the next line
		ASosed* const Neighbour = Sosed;
		FHuntTask* Hunt = new FHuntTask(Neighbour);
		Root->Set(Hunt);
		Hunt->Set(NewSoundCheck(Neighbour, Location, Item));
		Hunt->State = 3;
	}
	return true;
}

bool FIdleTask::SeeItem(AFlatActor* Item)
{
	if (Sosed->KnowsItem(Item))
	{
		return true;
	}
	Sosed->RememberItem(Item);

	const EFlatMode Mode = Item->FlatComponent->Mode;
	if (Mode != EFlatMode::FM_Free && Mode != EFlatMode::FM_Fixed && Mode != EFlatMode::FM_Hold)
	{
		return true;
	}
	bool bSame = true;
	Item->HelperComponent->OnCompareState.Broadcast(1, bSame);
	if (bSame)
	{
		return true;
	}

	// Twenty changed things make him suspicious
	Sosed->Suspicion += 0.05f;
	if (Sosed->Suspicion >= 1.0f)
	{
		Item->HelperComponent->SaveState(1);
		// This task is deleted by the second line
		ASosed* const Neighbour = Sosed;
		FHuntTask* Hunt = new FHuntTask(Neighbour);
		Neighbour->RootTask->Set(Hunt);
		Hunt->Set(new FReactionTask(Neighbour, Item));
		Hunt->State = 3;
	}
	else
	{
		Set(new FRestoreTask(Sosed, Item));
	}
	return true;
}

// ---------------------------------------------------------------- Hunt

FHuntTask::FHuntTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Hunt"))
	, Count(0)
	, MaxCount(0)
	, State(0)
{
}

void FHuntTask::Start()
{
	// Not if he already has something to check. In the exe he then also keeps his old speed.
	if (State != 0)
	{
		return;
	}
	Sosed->GetCharacterMovement()->MaxWalkSpeed = 350.0f;
	Count = 0;
	State = 1;
	MaxCount = FMath::Rand() % 3 + 1;
	Set(new FPatrulTask(Sosed));
	Sosed->DropSecondHand();
	Sosed->DropFirstHand();
}

void FHuntTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (!Current() || IsCurrentDone())
	{
		if (State == 2 || State == 3)
		{
			State = 1;
			Set(new FPatrulTask(Sosed));
		}
		else if (State == 1 || (State == 5 && Count < MaxCount))
		{
			++Count;
			State = 4;
			Set(new FPerambulationTask(Sosed));
		}
		else if (State == 4)
		{
			Set(new FAmbushTask(Sosed));
			State = 5;
		}
		else if (State == 5)
		{
			Sosed->RootTask->Set(new FIdleTask(Sosed));
			return;
		}
	}

	if (Sosed->Sight == SS_Seen)
	{
		Sosed->RootTask->Set(new FAttackTask(Sosed));
	}
}

bool FHuntTask::HearSound(const FSound& Sound, const FVector& Location, AActor* Source)
{
	if (Sosed->GetHumanVisibility(false) > 0.0f)
	{
		Sosed->RootTask->Set(new FAttackTask(Sosed));
	}
	else if (!Sosed->KnowsSound(Sound))
	{
		Sosed->RememberSound(Sound, Location);
		Set(new FLookAroundTask(Sosed, Location, 5.0f));
		State = 3;
	}
	return true;
}

bool FHuntTask::SeeItem(AFlatActor* Item)
{
	if (Sosed->KnowsItem(Item))
	{
		return true;
	}
	Sosed->RememberItem(Item);

	bool bSame = true;
	Item->HelperComponent->OnCompareState.Broadcast(1, bSame);
	if (!bSame)
	{
		Item->HelperComponent->SaveState(1);
		if (State == 1 || State == 4)
		{
			Set(new FReactionTask(Sosed, Item));
			State = 2;
		}
	}
	return true;
}

// ---------------------------------------------------------------- Attack

FAttackTask::FAttackTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Attack"))
	, State(0)
	, PlanTime(0.0f)
	, LostTime(0.0f)
	, ThrowTime(0.0f)
{
}

void FAttackTask::Start()
{
	Sosed->ResetAnimation();
	Sosed->GetCharacterMovement()->MaxWalkSpeed = 400.0f;
	PlanTime = 0.0f;
	State = 0;
	ThrowTime = FMath::FRand() * 2.0f + 3.0f;
}

void FAttackTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	AHuman* Human = AHuman::Get();
	if (!Human)
	{
		return;
	}

	if (State == 0)
	{
		if (Human->Mode == HM_Cupboard && Human->CupboardTime < 2.0f)
		{
			// He saw where the player went
			Set(new FInsideCupboardTask(Sosed, (AStand*)Human->Cupboard));
			State = 4;
		}
		else if (Human->Mode == HM_Bed && Human->BedTime < 2.0f)
		{
			Set(new FUnderBedTask(Sosed, (ABed*)Human->Bed));
			State = 4;
		}
		else
		{
			PlanTime -= DeltaSeconds;
			const FSosedTask* Task = Current();
			if ((!Task || Task->bFinished || (PlanTime <= 0.0f && (Task->CanLeave() || !Task->bStarted))) && !IsHumanHidden(Human))
			{
				Set(new FInterceptTask(Sosed));
				if (IsCurrentDone())
				{
					// Not straight ahead, so along a path
					UNavigationSystem* Navigation = Sosed->GetWorld()->GetNavigationSystem();
					const FVector HumanLocation = Human->GetActorLocation();
					FNavLocation Point;
					if (Navigation && Navigation->ProjectPointToNavigation(HumanLocation, Point, INVALID_NAVEXTENT, Navigation->GetMainNavData(FNavigationSystem::DontCreate)))
					{
						Set(new FMoveTask(Sosed, Point.Location));
					}
					else if (Navigation && Navigation->GetRandomReachablePointInRadius(HumanLocation, Human->GetCapsuleComponent()->GetScaledCapsuleRadius() * 1.2f, Point))
					{
						Set(new FMoveTask(Sosed, Point.Location));
					}
					else
					{
						Set(new FMoveTask(Sosed, Human));
					}
				}
				PlanTime = 0.5f;
			}

			if (Sosed->Sight == SS_Seen)
			{
				LostTime = 0.0f;
			}
			else
			{
				LostTime += DeltaSeconds;
				if (LostTime >= 20.0f && IsLeavable())
				{
					Set(new FMoveTask(Sosed, Human));
					State = 1;
				}
			}
		}
	}
	else if (State == 1 || State == 2)
	{
		if (Sosed->Sight == SS_Seen)
		{
			PlanTime = 0.0f;
			State = 0;
		}
		else if (IsCurrentDone())
		{
			if (State == 1)
			{
				Set(new FLookAroundTask(Sosed, 5.0f));
				State = 2;
			}
			else
			{
				Sosed->RootTask->Set(new FHuntTask(Sosed));
				return;
			}
		}
	}
	else if (State == 4 && IsCurrentDone())
	{
		State = 0;
		Set(nullptr);
	}

	if (State == 3)
	{
		return;
	}

	const FVector Delta = Human->GetActorLocation() - Sosed->GetActorLocation();
	if (Delta.Size2D() <= 120.0f
		&& FMath::Abs(Delta.Z) < (Sosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + Human->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) * 1.3f
		&& Sosed->GetHumanVisibility(true) > 0.0f
		&& (Human->Mode == HM_Walk || Human->Mode == HM_Mantrap || Human->Mode == HM_Banana))
	{
		State = 3;
		Human->Caught(Sosed->GetActorLocation());
		Sosed->SetYaw(SosedSearch::GetYaw(Sosed->GetActorLocation(), Human->GetActorLocation()));
		Set(new FAnimTask(Sosed, Sosed->Animations.Choke, 1, false));
	}

	ThrowTime -= DeltaSeconds;
	if (ThrowTime <= 0.0f)
	{
		ThrowTime = FMath::FRand() * 2.0f + 3.0f;
		const FSosedTask* Task = Current();
		// Not while he does something on the way, like opening a door
		if (Sosed->Sight == SS_Seen && (!Task || !Task->Current()))
		{
			Throw();
		}
	}
}

void FAttackTask::Throw()
{
	const ATraps* Traps = ATraps::Get();
	const AHuman* Human = AHuman::Get();
	if (!Traps)
	{
		return;
	}

	AFlatActor* Item = nullptr;
	if (FMath::Rand() % 100 < 25)
	{
		AMantrap* Mantrap = Traps->MantrapClass ? Sosed->GetWorld()->SpawnActor<AMantrap>(Traps->MantrapClass) : nullptr;
		if (Mantrap)
		{
			Mantrap->FlatComponent->bRemoveOnReset = true;
			Mantrap->SetActorLocation(Sosed->GetEyeLocation());
			Mantrap->Arm(EMantrapHost::MH_Sosed);
			Mantrap->FlatComponent->SetMode(EFlatMode::FM_Free);
		}
		Item = Mantrap;
	}
	else
	{
		Item = Traps->TomatoClass ? Sosed->GetWorld()->SpawnActor<ATomato>(Traps->TomatoClass) : nullptr;
		if (Item)
		{
			Item->FlatComponent->bRemoveOnReset = true;
			Item->SetActorLocation(Sosed->GetEyeLocation());
		}
	}
	if (!Item)
	{
		return;
	}

	const FVector Target = Human->GetActorLocation() + FVector(0.0f, 0.0f, Human->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.75f);
	Item->GetRootPrimitive()->SetPhysicsLinearVelocity((Target - Item->GetActorLocation()).GetSafeNormal() * 3000.0f);
	const FVector Side = FRotator(0.0f, 90.0f, 0.0f).RotateVector((Human->GetActorLocation() - Sosed->GetActorLocation()).GetSafeNormal());
	Item->GetRootPrimitive()->SetPhysicsAngularVelocity(Side * 720.0f);
}

FInterceptTask::FInterceptTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Intercept"))
{
}

bool FInterceptTask::IsWayFree() const
{
	AHuman* Human = AHuman::Get();
	if (!Human || IsHumanHidden(Human))
	{
		return false;
	}
	const float HalfHeight = Sosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector Up(0.0f, 0.0f, HalfHeight * 0.4f);
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Sosed);
	Params.AddIgnoredActor(Human);
	FHitResult Hit;
	return !Sosed->GetWorld()->SweepSingleByChannel(Hit, Sosed->GetActorLocation() + Up, Human->GetActorLocation() + Up, FQuat::Identity, ECC_PhysicsBody,
		FCollisionShape::MakeCapsule(Sosed->GetCapsuleComponent()->GetScaledCapsuleRadius(), HalfHeight * 0.8f), Params);
}

void FInterceptTask::Start()
{
	if (!IsWayFree())
	{
		Finish(true);
	}
}

void FInterceptTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished)
	{
		return;
	}
	if (!IsWayFree())
	{
		Finish(true);
		return;
	}
	const FRotator Rotation = (AHuman::Get()->GetActorLocation() - Sosed->GetActorLocation()).GetSafeNormal().Rotation();
	Sosed->SetYaw(Rotation.Yaw);
	Sosed->AddMovementInput(Rotation.Vector(), 1.0f);
}

// ---------------------------------------------------------------- Ambush

FAmbushTask::FAmbushTask(ASosed* InSosed)
	: FSosedTask(InSosed, TEXT("Ambush"))
	, State(0)
{
}

void FAmbushTask::Start()
{
	for (const APoint* Point : SosedSearch::GetActors<APoint>())
	{
		if (Point->Type == EPointType::PT_Ambush)
		{
			State = 0;
			Set(new FMoveTask(Sosed, Point->GetActorLocation()));
			break;
		}
	}
	if (!Current())
	{
		Finish(true);
	}
}

void FAmbushTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (IsCurrentDone())
	{
		if (State == 0)
		{
			Set(new FWaitTask(Sosed, 60.0f));
			State = 1;
		}
		else
		{
			Finish(true);
		}
	}
}

// ---------------------------------------------------------------- Visiting places

FVisitTask::FVisitTask(ASosed* InSosed, const TCHAR* InName)
	: FSosedTask(InSosed, InName)
	, State(0)
{
}

void FVisitTask::GoNext(TArray<FTrapPlace*>& List)
{
	if (List.Num() == 0)
	{
		Finish(true);
		return;
	}
	const FTrapPlace* Place = List[0];
	if (Place->Cupboard)
	{
		Set(new FInsideCupboardTask(Sosed, Place->Cupboard));
		State = 1;
	}
	else if (Place->Bed)
	{
		Set(new FUnderBedTask(Sosed, Place->Bed));
		State = 1;
	}
	else
	{
		Set(new FMoveTask(Sosed, Place->Location));
		State = 0;
	}
	List.RemoveAt(0);
}

// All places he can walk to
static TArray<FTrapPlace*> GetPlacesWithoutWindows()
{
	TArray<FTrapPlace*> Places;
	if (ATraps* Traps = ATraps::Get())
	{
		for (FTrapPlace& Place : Traps->Places)
		{
			if (!Place.Window)
			{
				Places.Add(&Place);
			}
		}
	}
	return Places;
}

FReactionTask::FReactionTask(ASosed* InSosed, AFlatActor* Item)
	: FVisitTask(InSosed, TEXT("Reaction"))
	, Door(Cast<ADoor>(Item))
	, Window(Cast<AWindow>(Item))
	, OtherSide(Item->GetActorLocation())
	, OtherYaw(0.0f)
	, bOtherSide(false)
{
}

void FReactionTask::Start()
{
	if (Door || Window)
	{
		const FVector Center = Door ? Door->GetCenterPoint() : Window->GetCenterPoint();
		const float NormalYaw = Door ? SosedSearch::GetDoorNormal(Door).Rotation().Yaw : Window->GetActorRotation().Yaw + 90.0f;
		const FVector Normal = Door ? SosedSearch::GetDoorNormal(Door) * 100.0f
			: FRotator(Window->GetActorRotation().Pitch, NormalYaw, Window->GetActorRotation().Roll).Vector() * 200.0f;

		// The nearer side first. The yaw turns him away from the door.
		FVector First = Center + Normal;
		FVector Second = Center - Normal;
		const FVector Location = Sosed->GetActorLocation();
		const bool bSwapped = (Location - First).Size2D() > (Location - Second).Size2D();
		if (bSwapped)
		{
			Swap(First, Second);
		}
		Set(new FMoveTask(Sosed, First, bSwapped ? NormalYaw - 180.0f : NormalYaw));
		State = 0;
		bOtherSide = true;
		OtherYaw = bSwapped ? NormalYaw : NormalYaw - 180.0f;
		OtherSide = Second;
		return;
	}

	// Everything else: the places around it
	ATraps* Traps = ATraps::Get();
	FTrapPlace* Nearest = nullptr;
	float NearestDistance = 0.0f;
	if (Traps)
	{
		for (FTrapPlace& Place : Traps->Places)
		{
			const float Distance = (Place.Location - OtherSide).Size2D();
			if (!Nearest || Distance < NearestDistance)
			{
				Nearest = &Place;
				NearestDistance = Distance;
			}
		}
	}
	if (Nearest)
	{
		for (FTrapPlace& Place : Traps->Places)
		{
			if ((Place.Location - Nearest->Location).Size2D() < 500.0f)
			{
				Places.Add(&Place);
			}
		}
		Places.Sort([](const FTrapPlace& A, const FTrapPlace& B) { return A.Weight > B.Weight; });
	}
	GoNext(Places);
}

void FReactionTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	if (State == 0)
	{
		if (Door || Window)
		{
			if (IsCurrentOk())
			{
				// The exe does not go on to State 1 here. So he keeps looking around at the door or window until
				// he sees or hears something else, and only goes to the other side if he could not get to this one.
				Set(new FLookAroundTask(Sosed, 1.0f));
			}
			else if (bOtherSide)
			{
				bOtherSide = false;
				Set(new FMoveTask(Sosed, OtherSide, OtherYaw));
			}
			else
			{
				Finish(true);
			}
		}
		else if (IsCurrentOk())
		{
			if (const APoint* Point = SosedSearch::GetNearest(SosedSearch::GetActors<APoint>(), Sosed->GetActorLocation()))
			{
				Sosed->SetYaw((Point->GetActorLocation() - Sosed->GetActorLocation()).Rotation().Yaw);
			}
			Set(new FLookAroundTask(Sosed, 1.0f));
			State = 1;
		}
		else
		{
			GoNext(Places);
		}
	}
	else if (State == 1)
	{
		if (Door || Window)
		{
			Set(new FMoveTask(Sosed, OtherSide, OtherYaw));
			bOtherSide = false;
			State = 0;
		}
		else
		{
			GoNext(Places);
		}
	}
}

FPerambulationTask::FPerambulationTask(ASosed* InSosed)
	: FVisitTask(InSosed, TEXT("Perambulation"))
{
}

void FPerambulationTask::Start()
{
	TArray<FTrapPlace*> Left = GetPlacesWithoutWindows();
	while (Left.Num() > 0)
	{
		int32 Best = 0;
		for (int32 Index = 1; Index < Left.Num(); ++Index)
		{
			if (Places.Num() == 0 ? Left[Index]->Weight > Left[Best]->Weight
				: (Left[Index]->Location - Places.Last()->Location).Size2D() < (Left[Best]->Location - Places.Last()->Location).Size2D())
			{
				Best = Index;
			}
		}
		Places.Add(Left[Best]);
		Left.RemoveAt(Best);
	}
	GoNext(Places);
}

void FPerambulationTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	if (State == 0)
	{
		if (IsCurrentOk())
		{
			Set(new FLookAroundTask(Sosed, 1.0f));
		}
		State = 1;
	}
	else
	{
		GoNext(Places);
	}
}

FPatrulTask::FPatrulTask(ASosed* InSosed)
	: FVisitTask(InSosed, TEXT("Patrul"))
	, GroupCount(0)
	, MaxGroups(0)
{
}

void FPatrulTask::PickGroup()
{
	if (Places.Num() == 0)
	{
		return;
	}
	const FTrapPlace* Lowest = Places[0];
	for (const FTrapPlace* Place : Places)
	{
		if (Place->Weight < Lowest->Weight)
		{
			Lowest = Place;
		}
	}
	const FVector Center = Lowest->Location;
	for (int32 Index = 0; Index < Places.Num();)
	{
		if ((Places[Index]->Location - Center).Size2D() < 500.0f)
		{
			Group.Add(Places[Index]);
			Places.RemoveAt(Index);
		}
		else
		{
			++Index;
		}
	}
}

void FPatrulTask::Start()
{
	GroupCount = 1;
	MaxGroups = FMath::Rand() % 3 + 2;
	Places = GetPlacesWithoutWindows();
	PickGroup();
	GoNext(Group);
}

void FPatrulTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (bFinished || !IsCurrentDone())
	{
		return;
	}
	if (State == 0)
	{
		if (IsCurrentOk())
		{
			Set(new FLookAroundTask(Sosed, 1.0f));
		}
		State = 1;
		return;
	}
	if (Group.Num() == 0)
	{
		if (GroupCount >= MaxGroups)
		{
			Finish(true);
			return;
		}
		++GroupCount;
		PickGroup();
	}
	GoNext(Group);
}
