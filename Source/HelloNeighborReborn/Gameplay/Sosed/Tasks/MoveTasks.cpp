// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Tasks/MoveTasks.h"
#include "Gameplay/Sosed/Tasks/BasicTasks.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "AI/Navigation/NavFilters/NavigationQueryFilter.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Caller.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/DoorPart.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/OutDoors.h"
#include "Gameplay/Objects/Switcher.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "Gameplay/Sosed/Navigation/NavQueryFilters.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Sosed/SosedPathFollowingComponent.h"

static float GetRadius(const ASosed* Sosed)
{
	return Sosed->GetCapsuleComponent()->GetScaledCapsuleRadius();
}

static float GetHalfHeight(const ASosed* Sosed)
{
	return Sosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

static bool HasAreaFlag(const FNavPathPoint& Point, ENavAreaFlag Flag)
{
	return ((FNavMeshNodeFlags(Point.Flags).AreaFlags >> (uint8)Flag) & 1) != 0;
}

// The place from which he uses an item, if one was set
static bool HasUsePoint(const UFlatComponent* Flat)
{
	return Flat->SosedPoint.DeltaRotationYaw != 0.0f || !Flat->SosedPoint.DeltaLocation.IsZero();
}

static FVector GetUsePoint(const AFlatActor* Item)
{
	return Item->GetActorLocation() + Item->GetActorRotation().RotateVector(Item->FlatComponent->SosedPoint.DeltaLocation);
}

// ---------------------------------------------------------------- Straight ahead

FMoveDirTask::FMoveDirTask(ASosed* InSosed, const FVector& InTarget)
	: FSosedTask(InSosed, TEXT("MoveDir"))
	, Target(InTarget)
	, LastDelta(FVector::ZeroVector)
	, StuckTime(0.0f)
	, bHasYaw(false)
	, Yaw(0.0f)
{
}

FMoveDirTask::FMoveDirTask(ASosed* InSosed, const FVector& InTarget, float InYaw)
	: FSosedTask(InSosed, TEXT("MoveDir"))
	, Target(InTarget)
	, LastDelta(FVector::ZeroVector)
	, StuckTime(0.0f)
	, bHasYaw(true)
	, Yaw(InYaw)
{
}

void FMoveDirTask::Start()
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Sosed);
	FHitResult Hit;
	if (Sosed->GetWorld()->LineTraceSingleByChannel(Hit, Target, Target - FVector(0.0f, 0.0f, GetHalfHeight(Sosed) * 2.0f), ECC_PhysicsBody, Params))
	{
		Target = Hit.ImpactPoint + FVector(0.0f, 0.0f, GetHalfHeight(Sosed));
	}
	LastDelta = Target - Sosed->GetActorLocation();
	Sosed->SetYaw(LastDelta.GetSafeNormal().Rotation().Yaw);
	Sosed->AddMovementInput(LastDelta.GetSafeNormal(), 1.0f);
}

void FMoveDirTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	const FVector Delta = Target - Sosed->GetActorLocation();
	const float Left = Delta.Size2D();
	const float LastLeft = LastDelta.Size2D();
	if (Left > LastLeft || StuckTime >= 2.0f)
	{
		Sosed->SetActorLocation(Target);
		if (bHasYaw)
		{
			Sosed->SetYaw(Yaw);
		}
		Finish(true);
		return;
	}
	StuckTime = Left == LastLeft ? StuckTime + DeltaSeconds : 0.0f;
	LastDelta = Delta;
	Sosed->AddMovementInput(Delta.GetSafeNormal(), 1.0f);
}

// ---------------------------------------------------------------- Along one path

/** Tasks that wait for a path. The exe gives the task itself to the navigation, which can still answer after it was deleted. */
static TMap<uint32, FMoveLowTask*> WaitingForPath;

/** The task that is giving its path to the path following. A door right in front of him deletes the task during that call. */
static FMoveLowTask* RequestingMove = nullptr;

FMoveLowTask::FMoveLowTask(ASosed* InSosed, const FVector& InLocation, bool bInStatic)
	: FSosedTask(InSosed, TEXT("MoveLow"))
	, State(0)
	, PathFollowing(nullptr)
	, Location(InLocation)
	, Goal(FVector::ZeroVector)
	, bStatic(bInStatic)
	, PathQuery(INVALID_NAVQUERYID)
	, StuckTime(0.0f)
{
}

FMoveLowTask::FMoveLowTask(ASosed* InSosed, AActor* InTarget, bool bInStatic)
	: FSosedTask(InSosed, TEXT("MoveLow"))
	, State(0)
	, PathFollowing(nullptr)
	, Location(FVector::ZeroVector)
	, Goal(FVector::ZeroVector)
	, Target(InTarget)
	, bStatic(bInStatic)
	, PathQuery(INVALID_NAVQUERYID)
	, StuckTime(0.0f)
{
}

FMoveLowTask::~FMoveLowTask()
{
	if (RequestingMove == this)
	{
		RequestingMove = nullptr;
	}
	if (bStarted)
	{
		if (PathFollowing)
		{
			PathFollowing->OnMoveFinished.Remove(MoveFinishedHandle);
		}
		WaitingForPath.Remove(PathQuery);
		UNavigationSystem* Navigation = Sosed->GetWorld() ? Sosed->GetWorld()->GetNavigationSystem() : nullptr;
		if (Navigation && PathQuery != INVALID_NAVQUERYID)
		{
			Navigation->AbortAsyncFindPathRequest(PathQuery);
		}
	}
}

void FMoveLowTask::Start()
{
	State = 0;
	AController* Controller = Sosed->GetController();
	UNavigationSystem* Navigation = Sosed->GetWorld()->GetNavigationSystem();
	if (!Controller || !Navigation)
	{
		return;
	}
	Controller->InitNavigationControl(PathFollowing);
	if (PathFollowing)
	{
		MoveFinishedHandle = PathFollowing->OnMoveFinished.AddRaw(this, &FMoveLowTask::OnMoveFinished);
	}

	const ANavigationData* NavData = Navigation->GetNavDataForProps(Controller->GetNavAgentPropertiesRef());
	if (NavData)
	{
		const TSubclassOf<UNavigationQueryFilter> FilterClass = bStatic ? UNavQueryFilterStatic::StaticClass() : UNavQueryFilterDynamic::StaticClass();
		Filter = UNavigationQueryFilter::GetQueryFilter(*NavData, FilterClass)->GetCopy();
	}
}

void FMoveLowTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (Target.IsStale(true) || !PathFollowing || !Filter.IsValid())
	{
		// The target was destroyed, or the level has no navigation. The exe has no check for this.
		Finish(false);
		return;
	}
	if (State == 0 && !UNavigationSystem::IsNavigationBeingBuilt(Sosed->GetWorld()))
	{
		FindPath();
	}
	if (State == 2)
	{
		if (Sosed->GetVelocity().Size() <= 10.0f)
		{
			StuckTime += DeltaSeconds;
			if (StuckTime > 0.1f)
			{
				++Sosed->StuckCount;
				StuckTime = 0.0f;
			}
		}
		PushItems();
	}
}

void FMoveLowTask::FindPath()
{
	if (AActor* Actor = Target.Get())
	{
		const float Radius = FMath::Max(Actor->GetRootComponent()->Bounds.SphereRadius, 120.0f);
		const AFlatActor* Item = Cast<AFlatActor>(Actor);
		const bool bUsePoint = Item && HasUsePoint(Item->FlatComponent);
		if (!(bUsePoint && FindPointNear(GetUsePoint(Item), Radius, Goal))
			&& !FindPointNear(bUsePoint ? Actor->GetActorLocation() : SosedSearch::GetCenter(Actor), Radius, Goal))
		{
			Goal = Actor->GetActorLocation();
			Finish(false);
			return;
		}
	}
	else if (!FindPointNear(Location, 120.0f, Goal))
	{
		Goal = Location;
		Finish(false);
		return;
	}

	AController* Controller = Sosed->GetController();
	UNavigationSystem* Navigation = Sosed->GetWorld()->GetNavigationSystem();
	const ANavigationData* NavData = Navigation->GetNavDataForProps(Controller->GetNavAgentPropertiesRef());
	const FPathFindingQuery Query(Controller, NavData, Sosed->GetActorLocation(), Goal, Filter);
	PathQuery = Navigation->FindPathAsync(Sosed->GetNavAgentPropertiesRef(), Query, FNavPathQueryDelegate::CreateStatic(&FMoveLowTask::OnPathFoundStatic), EPathFindingMode::Hierarchical);
	WaitingForPath.Add(PathQuery, this);
	State = 1;
}

void FMoveLowTask::OnPathFoundStatic(uint32 Query, ENavigationQueryResult::Type Result, FNavPathSharedPtr Path)
{
	FMoveLowTask* Task = nullptr;
	if (WaitingForPath.RemoveAndCopyValue(Query, Task))
	{
		Task->OnPathFound(Path, Result);
	}
}

void FMoveLowTask::OnPathFound(FNavPathSharedPtr Path, ENavigationQueryResult::Type Result)
{
	if (State != 1)
	{
		return;
	}
	if (Result == ENavigationQueryResult::Success && Path.IsValid() && Path->GetPathPoints().Num() > 0 && !Target.IsStale(true))
	{
		// Does the path end near enough?
		float Radius = GetRadius(Sosed) * 1.1f;
		FVector Center = Location;
		if (const AActor* Actor = Target.Get())
		{
			Radius += FMath::Max(Actor->GetRootComponent()->Bounds.SphereRadius, GetRadius(Sosed) * 2.1f);
			const AFlatActor* Item = Cast<AFlatActor>(Actor);
			Center = Item && HasUsePoint(Item->FlatComponent) ? GetUsePoint(Item) : SosedSearch::GetCenter(Actor);
		}
		const FVector End = Path->GetPathPoints().Last().Location;
		if ((End - Center).Size2D() < Radius && FMath::Abs(Center.Z - End.Z) <= GetHalfHeight(Sosed) * 1.5f && CanReach(Center, End))
		{
			State = 2;
			StuckTime = 0.0f;
			RequestingMove = this;
			const FAIRequestID Request = PathFollowing->RequestMove(Path, UPathFollowingComponent::FRequestCompletedSignature(), nullptr, -1.0f, true);
			if (RequestingMove == this)
			{
				MoveRequest = Request;
				RequestingMove = nullptr;
			}
			return;
		}
	}
	++Sosed->StuckCount;
	Finish(false);
}

void FMoveLowTask::OnMoveFinished(FAIRequestID Request, EPathFollowingResult::Type Result)
{
	if (Request != MoveRequest)
	{
		return;
	}
	if (Result == EPathFollowingResult::Success)
	{
		if (AFlatActor* Item = Cast<AFlatActor>(Target.Get()))
		{
			if (HasUsePoint(Item->FlatComponent))
			{
				Sosed->SetActorLocation(GetUsePoint(Item));
				Sosed->SetYaw(Item->GetActorRotation().Yaw + Item->FlatComponent->SosedPoint.DeltaRotationYaw);
			}
			Sosed->AddTouched(Item);
		}
		Finish(true);
	}
	else if (Result == EPathFollowingResult::Aborted)
	{
		State = 0;
	}
	else
	{
		++Sosed->StuckCount;
		Finish(false);
	}
}

bool FMoveLowTask::CanReach(const FVector& A, const FVector& B) const
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Sosed);
	if (AHuman* Human = AHuman::Get())
	{
		Params.AddIgnoredActor(Human);
	}
	if (AActor* Actor = Target.Get())
	{
		Params.AddIgnoredActor(Actor);
	}
	// What lies at one of the two points is no obstacle
	TArray<FOverlapResult> Overlaps;
	Sosed->GetWorld()->OverlapMultiByChannel(Overlaps, A, FQuat::Identity, ECC_PhysicsBody, FCollisionShape::MakeSphere(30.0f));
	TArray<FOverlapResult> OverlapsB;
	Sosed->GetWorld()->OverlapMultiByChannel(OverlapsB, B, FQuat::Identity, ECC_PhysicsBody, FCollisionShape::MakeSphere(30.0f));
	Overlaps.Append(OverlapsB);
	for (const FOverlapResult& Overlap : Overlaps)
	{
		if (AActor* Actor = Overlap.GetActor())
		{
			Params.AddIgnoredActor(Actor);
		}
	}
	FHitResult Hit;
	return !Sosed->GetWorld()->LineTraceSingleByChannel(Hit, A, B, ECC_PhysicsBody, Params);
}

bool FMoveLowTask::FindPointNear(const FVector& Origin, float MaxRadius, FVector& OutPoint) const
{
	const UNavigationSystem* Navigation = Sosed->GetWorld()->GetNavigationSystem();
	ANavigationData* NavData = const_cast<ANavigationData*>(Navigation->GetNavDataForProps(Sosed->GetController()->GetNavAgentPropertiesRef()));

	float Radius = GetRadius(Sosed) * 1.1f;
	while (true)
	{
		bool bFound = false;
		float NearestDistance = 0.0f;
		for (int32 Try = 0; Try < 100; ++Try)
		{
			FNavLocation Point;
			if (Navigation->GetRandomReachablePointInRadius(Origin, Radius, Point, NavData, Filter)
				&& CanReach(FVector(Point.Location.X, Point.Location.Y, Origin.Z), Origin))
			{
				const float Distance = FVector::Dist(Point.Location, Origin);
				if (!bFound || Distance < NearestDistance)
				{
					bFound = true;
					NearestDistance = Distance;
					OutPoint = Point.Location;
				}
			}
		}
		if (bFound)
		{
			return true;
		}
		if (Radius >= MaxRadius)
		{
			return false;
		}
		Radius = FMath::Min(Radius * 1.75f, MaxRadius);
	}
}

void FMoveLowTask::PushItems()
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Sosed);
	if (AHuman* Human = AHuman::Get())
	{
		Params.AddIgnoredActor(Human);
	}
	TArray<FOverlapResult> Overlaps;
	if (!Sosed->GetWorld()->OverlapMultiByChannel(Overlaps, Sosed->GetActorLocation(), FQuat::Identity, ECC_PhysicsBody,
		FCollisionShape::MakeCapsule(GetRadius(Sosed), GetHalfHeight(Sosed)), Params))
	{
		return;
	}

	// Nothing near these is pushed
	TArray<AActor*> Keep;
	for (const FTouchedItem& Touched : Sosed->TouchedItems)
	{
		if (Touched.Item.IsValid())
		{
			Keep.Add(Touched.Item.Get());
		}
	}
	if (Target.IsValid())
	{
		Keep.Add(Target.Get());
	}

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AFlatActor* Item = Cast<AFlatActor>(Overlap.GetActor());
		if (!Item || Item == Target.Get()
			|| Item->FlatComponent->Type != EFlatType::FT_Physic || Item->FlatComponent->Mode != EFlatMode::FM_Free
			|| Sosed->WasTouched(Item)
			|| Item->GetRootPrimitive()->GetCollisionResponseToChannel(ECC_Human) != ECR_Block)
		{
			continue;
		}
		bool bNearKeep = false;
		for (const AActor* Actor : Keep)
		{
			bNearKeep |= FVector::Dist(SosedSearch::GetCenter(Actor), SosedSearch::GetCenter(Item)) < 150.0f;
		}
		if (bNearKeep)
		{
			continue;
		}
		FVector Direction = (SosedSearch::GetCenter(Item) - Sosed->GetActorLocation()).GetSafeNormal2D() * 500.0f;
		Direction.Z = 250.0f;
		Item->GetRootPrimitive()->SetPhysicsLinearVelocity(Direction);
		Sosed->AddTouched(Item);
	}
}

// ---------------------------------------------------------------- With everything on the way

FMoveTask::FMoveTask(ASosed* InSosed, const FVector& InLocation)
	: FSosedTask(InSosed, TEXT("Move"))
	, Location(InLocation)
{
	Init();
}

FMoveTask::FMoveTask(ASosed* InSosed, const FVector& InLocation, float InYaw)
	: FSosedTask(InSosed, TEXT("Move"))
	, Location(InLocation)
{
	Init();
	bHasYaw = true;
	Yaw = InYaw;
}

FMoveTask::FMoveTask(ASosed* InSosed, AActor* InTarget)
	: FSosedTask(InSosed, TEXT("Move"))
	, Target(InTarget)
	, Location(FVector::ZeroVector)
{
	Init();
}

void FMoveTask::Init()
{
	State = 0;
	PathFollowing = nullptr;
	Switcher = nullptr;
	Mechanic = nullptr;
	bHasYaw = false;
	Yaw = 0.0f;
}

FMoveTask::~FMoveTask()
{
	if (bStarted)
	{
		if (PathFollowing)
		{
			PathFollowing->OnPathSegment.Remove(PathSegmentHandle);
		}
		if (Sosed->GetController())
		{
			Sosed->GetController()->StopMovement();
		}
	}
}

FMoveLowTask* FMoveTask::NewMoveLow(bool bStatic) const
{
	return Target.IsValid() ? new FMoveLowTask(Sosed, Target.Get(), bStatic) : new FMoveLowTask(Sosed, Location, bStatic);
}

void FMoveTask::Start()
{
	Mechanic = nullptr;
	Switcher = nullptr;
	UPathFollowingComponent* Component = nullptr;
	if (Sosed->GetController())
	{
		Sosed->GetController()->InitNavigationControl(Component);
	}
	PathFollowing = Cast<USosedPathFollowingComponent>(Component);
	if (PathFollowing)
	{
		PathSegmentHandle = PathFollowing->OnPathSegment.AddRaw(this, &FMoveTask::OnPathSegment);
	}

	const AElevator* Elevator = SosedSearch::GetElevatorAround(Sosed->GetActorLocation());
	if (!Elevator)
	{
		Set(NewMoveLow(true));
		State = 1;
		return;
	}

	// He is in an elevator: take it to the floor of the target first
	const float GoalZ = Target.IsValid() ? SosedSearch::GetCenter(Target.Get()).Z : Location.Z;
	AOutDoors* Nearest = nullptr;
	float NearestDistance = 0.0f;
	for (AOutDoors* OutDoors : SosedSearch::GetActors<AOutDoors>())
	{
		const float Distance = FMath::Abs(SosedSearch::GetCenter(OutDoors).Z - GoalZ);
		if (!Nearest || Distance < NearestDistance)
		{
			Nearest = OutDoors;
			NearestDistance = Distance;
		}
	}
	if (Nearest)
	{
		const FVector Direction = (Nearest->GetActorLocation() - Elevator->GetActorLocation()).GetSafeNormal2D();
		const FVector Outside = SosedSearch::GetCenter(Nearest) + Direction * 200.0f;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(Sosed);
		FHitResult Hit;
		if (Sosed->GetWorld()->LineTraceSingleByChannel(Hit, Outside, Outside - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody, Params))
		{
			Set(new FElevatorTask(Sosed, Hit.ImpactPoint));
			State = 6;
		}
	}
}

void FMoveTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (Target.IsStale(true))
	{
		Finish(false);
		return;
	}
	if (!IsCurrentDone())
	{
		return;
	}
	switch (State)
	{
	case 0:
		Finish(IsCurrentOk());
		break;

	case 1:
		if (IsCurrentOk())
		{
			if (bHasYaw)
			{
				Sosed->SetYaw(Yaw);
			}
			Finish(true);
		}
		else
		{
			Set(NewMoveLow(false));
			State = 0;
		}
		break;

	case 2:
		if (IsCurrentOk())
		{
			UseSwitcher();
		}
		else if (Switcher)
		{
			for (ASwitcher* Tried : TriedSwitchers)
			{
				if (Tried == Switcher)
				{
					Finish(false);
					return;
				}
			}
			TriedSwitchers.AddTail(Switcher);
			Set(new FMoveLowTask(Sosed, Switcher, false));
			State = 3;
		}
		break;

	case 3:
		if (IsCurrentOk())
		{
			UseSwitcher();
		}
		else
		{
			Finish(false);
		}
		break;

	default:
		Set(NewMoveLow(true));
		State = 1;
		break;
	}
}

void FMoveTask::UseSwitcher()
{
	Set(new FActionTask(Sosed, Switcher, Mechanic));
	Switcher = nullptr;
	Mechanic = nullptr;
	State = 4;
}

void FMoveTask::OnPathSegment(int32 Index, FNavPathSharedPtr Path)
{
	const TArray<FNavPathPoint>& Points = Path->GetPathPoints();
	if (!Points.IsValidIndex(Index))
	{
		return;
	}
	const FVector Next = Points[FMath::Min(Index + 1, Points.Num() - 1)].Location;

	if (State != 6 && HasAreaFlag(Points[Index], ENavAreaFlag::Elevator))
	{
		Sosed->GetController()->StopMovement();
		Set(new FElevatorTask(Sosed, Next));
		State = 6;
		return;
	}
	if (State != 5 && (HasAreaFlag(Points[Index], ENavAreaFlag::Window) || HasAreaFlag(Points[Index], ENavAreaFlag::WindowLong)))
	{
		Sosed->GetController()->StopMovement();
		Set(new FJumpTask(Sosed, Next));
		State = 5;
		return;
	}
	if (State != 0 && State != 3)
	{
		return;
	}

	for (int32 Ahead = 0; Ahead < 3 && Index + Ahead < Points.Num(); ++Ahead)
	{
		const FNavPathPoint& Point = Points[Index + Ahead];
		if (Ahead == 0 && HasAreaFlag(Point, ENavAreaFlag::Door))
		{
			if (ADoor* Door = FindClosedDoor(Point.Location))
			{
				Sosed->GetController()->StopMovement();
				Set(new FDoorTask(Sosed, Door));
				State = 4;
				return;
			}
		}
		if (HasAreaFlag(Point, ENavAreaFlag::Mechanic))
		{
			if (AMechanic* Closed = FindClosedMechanic(Point.Location))
			{
				Sosed->GetController()->StopMovement();
				Mechanic = Closed;
				Switcher = FindSwitcher(Closed);
				if (Switcher)
				{
					Set(new FMoveLowTask(Sosed, Switcher, true));
					State = 2;
				}
				else
				{
					Finish(false);
				}
				return;
			}
		}
	}
}

ADoor* FMoveTask::FindClosedDoor(const FVector& Point) const
{
	TArray<FOverlapResult> Overlaps;
	Sosed->GetWorld()->OverlapMultiByChannel(Overlaps, Point, FQuat::Identity, ECC_Flat, FCollisionShape::MakeSphere(80.0f));
	for (const FOverlapResult& Overlap : Overlaps)
	{
		ADoor* Door = Cast<ADoor>(Overlap.GetActor());
		if (!Door || Door->bBroken)
		{
			continue;
		}
		for (int32 Part = 0; Part < Door->NumParts(); ++Part)
		{
			if (Door->PartState[Part] != DS_Open)
			{
				return Door;
			}
		}
	}
	return nullptr;
}

AMechanic* FMoveTask::FindClosedMechanic(const FVector& Point) const
{
	TArray<FOverlapResult> Overlaps;
	Sosed->GetWorld()->OverlapMultiByChannel(Overlaps, Point, FQuat::Identity, ECC_Flat, FCollisionShape::MakeSphere(80.0f));
	for (const FOverlapResult& Overlap : Overlaps)
	{
		AMechanic* Gate = Cast<AMechanic>(Overlap.GetActor());
		if (Gate && Gate->State != MS_AtEnd)
		{
			return Gate;
		}
	}
	return nullptr;
}

ASwitcher* FMoveTask::FindSwitcher(const AActor* Item)
{
	const UElectricComponent* Electric = UElectricComponent::Find(Item);
	if (!Electric)
	{
		return nullptr;
	}
	ASwitcher* Owner = Cast<ASwitcher>(Electric->GetOwner());
	if (Owner && Electric->HasPower())
	{
		return Electric->bLocalElectricity ? nullptr : Owner;
	}
	for (AElectric* Parent : Electric->ElectricParents)
	{
		if (Parent)
		{
			if (ASwitcher* Found = FindSwitcher(Parent))
			{
				return Found;
			}
		}
	}
	return nullptr;
}

// ---------------------------------------------------------------- Jumping

FJumpTask::FJumpTask(ASosed* InSosed, const FVector& InTarget)
	: FSosedTask(InSosed, TEXT("Jump"))
	, State(0)
	, Height(0.0f)
	, Target(InTarget)
	, From(FVector::ZeroVector)
	, SpeedZ(0.0f)
	, Speed(0.0f)
	, TotalTime(0.0f)
	, Time(0.0f)
	, Direction(FVector::ZeroVector)
{
}

void FJumpTask::Start()
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Sosed);
	FHitResult Hit;
	if (Sosed->GetWorld()->LineTraceSingleByChannel(Hit, Target + FVector(0.0f, 0.0f, 10.0f), Target - FVector(0.0f, 0.0f, GetHalfHeight(Sosed) * 1.5f), ECC_PhysicsBody, Params))
	{
		Target = Hit.ImpactPoint + FVector(0.0f, 0.0f, GetHalfHeight(Sosed));
	}

	From = Sosed->GetActorLocation();
	Sosed->SetYaw(SosedSearch::GetYaw(From, Target));
	State = 0;
	Time = 0.0f;
	Set(new FAnimTask(Sosed, Sosed->Animations.JumpStart, 1, false));

	// One metre up, or as high as the target; then down to the target
	const float Gravity = Sosed->GetWorld()->GetGravityZ();
	Height = 100.0f;
	float DownTime = 0.0f;
	if (From.Z + Height - Target.Z > 0.0f)
	{
		DownTime = FMath::Sqrt((From.Z + Height - Target.Z) * -2.0f / Gravity);
	}
	else
	{
		Height = Target.Z - From.Z;
	}
	const float UpTime = FMath::Sqrt(Height * -2.0f / Gravity);
	TotalTime = UpTime + DownTime;
	SpeedZ = -Gravity * UpTime;
	Speed = (Target - From).Size2D() / TotalTime;
	Direction = (Target - From).GetSafeNormal2D();
}

void FJumpTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (State == 0 && IsCurrentDone())
	{
		Set(new FAnimTask(Sosed, Sosed->Animations.JumpLoop, -1, false));
		State = 1;
	}

	Time += DeltaSeconds;
	if (State <= 1 && Time >= TotalTime - 0.1f)
	{
		State = 2;
		Set(new FAnimTask(Sosed, Sosed->Animations.JumpEnd, 1, true));
	}
	if (Time >= TotalTime)
	{
		Sosed->SetActorLocation(Target);
		Finish(true);
	}
	else
	{
		FVector Location = From + Direction * (Speed * Time);
		Location.Z = From.Z + SpeedZ * Time + 0.5f * Sosed->GetWorld()->GetGravityZ() * Time * Time;
		Sosed->SetActorLocation(Location);
	}
	BreakWindows();
}

void FJumpTask::BreakWindows()
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Sosed);
	TArray<FOverlapResult> Overlaps;
	Sosed->GetWorld()->OverlapMultiByChannel(Overlaps, Sosed->GetActorLocation(), FQuat::Identity, ECC_Flat,
		FCollisionShape::MakeCapsule(GetRadius(Sosed), GetHalfHeight(Sosed)), Params);
	for (const FOverlapResult& Overlap : Overlaps)
	{
		AWindow* Window = Cast<AWindow>(Overlap.GetActor());
		if (!Window)
		{
			continue;
		}
		const bool bCrashed[3] = { Window->bCrashed1, Window->bCrashed2, Window->bCrashed3 };
		for (int32 Pane = 0; Pane < 3; ++Pane)
		{
			if (!bCrashed[Pane] && Overlap.GetComponent() == Window->GetPane(Pane))
			{
				Window->SetCrashed(Pane, true, true);
			}
		}
	}
}

// ---------------------------------------------------------------- Doors

FDoorTask::FDoorTask(ASosed* InSosed, ADoor* InDoor)
	: FSosedTask(InSosed, TEXT("Door"))
	, State(0)
	, Door(InDoor)
	, Time(0.0f)
	, bOpened(0)
	, Knocks(0)
	, bKnocked(0)
{
}

FDoorTask::~FDoorTask()
{
	Sosed->ResetAnimation();
}

void FDoorTask::Start()
{
	Sosed->SetYaw(SosedSearch::GetYaw(Sosed->GetActorLocation(), Door->GetCenterPoint()));
	if (Door->Chair && !Door->IsFront(Sosed->GetActorLocation()))
	{
		State = 1;
		Time = 0.5f;
		AFlatActor::PlayItemSound(Door, Door->CantOpenSound, true, false);
	}
	else
	{
		State = 0;
		Set(new FAnimTask(Sosed, Sosed->Animations.OpenDoor, 1, true))->bAutoRemove = true;
		Time = 0.0f;
		bOpened = 0;
	}
}

void FDoorTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	if (State == 0)
	{
		bool bAllOpen = true;
		for (int32 Part = 0; Part < Door->NumParts(); ++Part)
		{
			bAllOpen &= Door->PartState[Part] == DS_Open;
		}
		if (bAllOpen)
		{
			Sosed->AddDoorToClose(Door);
			Finish(true);
		}
		else if (!bOpened)
		{
			Time += DeltaSeconds;
			if (Time >= 0.3f)
			{
				bOpened = 1;
				for (int32 Part = 0; Part < Door->NumParts(); ++Part)
				{
					if (Door->Chair)
					{
						Door->Chair->FlatComponent->SetMode(EFlatMode::FM_Free);
					}
					if (Door->PartState[Part] == DS_Closed)
					{
						Door->ActionComponent->Execute(Sosed, Door->GetPart(Part));
					}
				}
			}
		}
	}
	else if (State == 1)
	{
		Time -= DeltaSeconds;
		if (Time <= 0.0f)
		{
			Knocks = 0;
			bKnocked = 0;
			Set(new FAnimTask(Sosed, Sosed->Animations.KnockDoor, 1, false));
			State = 2;
		}
	}
	else if (State == 2)
	{
		if (Sosed->GetMesh()->GetPosition() > 0.58f && !bKnocked)
		{
			bKnocked = 1;
			AFlatActor::PlayItemSound(Door, Door->KnockSound, true, false);
			if (Knocks >= 2)
			{
				BreakDoor();
			}
		}
		if (IsCurrentDone())
		{
			++Knocks;
			if (Knocks >= 3)
			{
				Finish(true);
				return;
			}
			bKnocked = 0;
			Set(new FAnimTask(Sosed, Sosed->Animations.KnockDoor, 1, false));
		}
	}
}

void FDoorTask::BreakDoor()
{
	if (AChair* Chair = Door->Chair)
	{
		Chair->FlatComponent->SetMode(EFlatMode::FM_Free);
		Chair->GetRootPrimitive()->SetPhysicsLinearVelocity((SosedSearch::GetCenter(Chair) - Sosed->GetActorLocation()).GetSafeNormal() * 1000.0f);
	}
	for (ADoorPart* Piece : Door->Break())
	{
		Piece->GetRootPrimitive()->SetPhysicsLinearVelocity((SosedSearch::GetCenter(Piece) - Sosed->GetActorLocation()).GetSafeNormal() * 1000.0f);
	}
}

// ---------------------------------------------------------------- Elevator

FElevatorTask::FElevatorTask(ASosed* InSosed, const FVector& InTarget)
	: FSosedTask(InSosed, TEXT("Elevator"))
	, State(0)
	, Target(InTarget)
	, From(FVector::ZeroVector)
	, OutDoors(nullptr)
	, Elevator(nullptr)
{
}

void FElevatorTask::Start()
{
	Elevator = SosedSearch::GetElevatorAround(Sosed->GetActorLocation());
	if (Elevator)
	{
		State = 4;
		return;
	}
	State = 0;
	From = Sosed->GetActorLocation();
	Set(new FMoveLowTask(Sosed, SosedSearch::GetNearestCaller(From), true));
}

void FElevatorTask::Tick(float DeltaSeconds)
{
	FSosedTask::Tick(DeltaSeconds);

	const FVector Location = Sosed->GetActorLocation();
	if (State == 0)
	{
		if (IsCurrentDone())
		{
			ACaller* Caller = SosedSearch::GetNearestCaller(Location);
			OutDoors = SosedSearch::GetNearestOutDoors(Location);
			if (!Caller || !OutDoors || !Caller->Elevator)
			{
				Finish(false);
				return;
			}
			Caller->ActionComponent->Execute(Sosed, nullptr);
			Elevator = Caller->Elevator;
			Sosed->SetYaw(SosedSearch::GetYaw(Location, SosedSearch::GetCenter(OutDoors)));
			State = 1;
		}
	}
	else if (State == 1)
	{
		if (IsCurrentDone())
		{
			State = 2;
		}
	}
	else if (State == 2)
	{
		if (OutDoors->State == OS_Open)
		{
			FVector Inside = Elevator->GetActorLocation() + Elevator->GetActorRotation().RotateVector(Elevator->LiftCenter);
			Inside.Z = Location.Z;
			Set(new FMoveDirTask(Sosed, Inside, Elevator->GetActorRotation().Yaw + 90.0f));
			State = 4;
		}
		else if (Elevator->bArrived && OutDoors->State != OS_Opening)
		{
			Finish(true);
		}
	}
	else if (State == 4)
	{
		if (!Current() || IsCurrentDone())
		{
			if (ACaller* Caller = SosedSearch::GetNearestCaller(Target))
			{
				Elevator->MoveTo(Caller->Floor);
			}
			State = 6;
		}
	}
	else if (State == 6)
	{
		if (Elevator->bArrived == 1)
		{
			State = 7;
		}
	}
	else if (State == 7)
	{
		AOutDoors* Exit = SosedSearch::GetNearestOutDoors(Location);
		if (Exit && Exit->State == OS_Open)
		{
			Set(new FMoveDirTask(Sosed, Exit == SosedSearch::GetNearestOutDoors(Target) ? Target : SosedSearch::GetCenter(Exit)));
			State = 8;
		}
	}
	else if (State == 8 && IsCurrentDone())
	{
		Finish(true);
	}
}
