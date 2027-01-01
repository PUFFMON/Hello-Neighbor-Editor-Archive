// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Human/LeftHandleComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Human/InventoryComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"

ULeftHandleComponent::ULeftHandleComponent()
{
	bWantsInitializeComponent = true;
	PrimaryComponentTick.bCanEverTick = true;
	KeepHeight = -20.0f;
}

void ULeftHandleComponent::InitializeComponent()
{
	Super::InitializeComponent();
	Human = Cast<AHuman>(GetOwner());
}

void ULeftHandleComponent::Take(AFlatActor* NewItem, bool bInstant)
{
	Release();
	Item = NewItem;

	for (auto* Node = Released.GetHead(); Node; Node = Node->GetNextNode())
	{
		if (Node->GetValue().Item == NewItem)
		{
			Released.RemoveNode(Node);
			break;
		}
	}

	Item->FlatComponent->SetMode(EFlatMode::FM_HandleHuman);
	Human->GetCapsuleComponent()->GetMoveIgnoreActors().AddUnique(Item);

	if (bInstant)
	{
		State = LHS_Hold;
	}
	else
	{
		State = LHS_Fly;
		SwayPhase = 0.0f;
	}

	Item->OnTakeLeftHandle();
}

void ULeftHandleComponent::Release(bool bToInventory, int32 Slot)
{
	if (!Item)
	{
		return;
	}

	if (bToInventory)
	{
		State = LHS_Lower;
		RiseOffset = 5.0f;
		HeightOffset = 5.0f;
		InventorySlot = Slot;
		return;
	}

	// Stand it upright
	UPrimitiveComponent* Root = Item->GetRootPrimitive();
	Item->SetActorRotation(FRotator(0.0f, Item->GetActorRotation().Yaw, 0.0f));
	Root->UpdateBounds();
	Root->SetPhysicsLinearVelocity(FVector::ZeroVector);

	FVector EyeLocation;
	FRotator EyeRotation;
	Human->GetController()->GetActorEyesViewPoint(EyeLocation, EyeRotation);
	if (EyeRotation.Pitch > 180.0f && EyeRotation.Pitch < 300.0f)
	{
		// Not closer to the player's feet than 60 degrees down
		EyeRotation.Pitch = 300.0f;
	}
	const FVector Look = EyeRotation.Vector();

	FVector Center;
	FVector Extent;
	Item->GetActorBounds(true, Center, Extent);
	Center -= Item->GetTargetLocation();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Item);
	Params.AddIgnoredActor(Human);

	FHitResult Hit;
	FVector Location = EyeLocation + Look * Human->PassiveDistance;
	bool bPlaced = false;

	if (GetWorld()->LineTraceSingleByChannel(Hit, EyeLocation, EyeLocation + Look * Human->ActiveDistance, ECC_PhysicsBody, Params))
	{
		const FVector Normal = Hit.ImpactNormal;
		const FVector OnSurface = Hit.ImpactPoint - Center + FVector(0.0f, 0.0f, 1.0f);
		bPlaced = true;

		// The original has no Abs() here: a ceiling is not used as a surface
		if (Normal.Z > 0.75f)
		{
			Location = OnSurface + FVector(0.0f, 0.0f, Extent.Z);
		}
		else if (FMath::Abs(Normal.Y) > 0.75f)
		{
			Location = OnSurface + FVector(0.0f, Normal.Y > 0.0f ? Extent.Y : -Extent.Y, 0.0f);
		}
		else if (FMath::Abs(Normal.X) > 0.75f)
		{
			Location = OnSurface + FVector(Normal.X > 0.0f ? Extent.X : -Extent.X, 0.0f, 0.0f);
		}
		else
		{
			bPlaced = false;
		}
	}

	if (!bPlaced && GetWorld()->SweepSingleByChannel(Hit, EyeLocation, EyeLocation + Look * Human->PassiveDistance,
		Item->GetActorRotation().Quaternion(), ECC_PhysicsBody, Root->GetCollisionShape(), Params))
	{
		Location = Hit.Location;
	}

	Item->SetActorLocation(Location);
	Item->FlatComponent->PendingMode = EFlatMode::FM_Free;
	Item->FlatComponent->PendingTime = 0.05f;
	State = LHS_Idle;

	bool bListed = false;
	for (auto* Node = Released.GetHead(); Node; Node = Node->GetNextNode())
	{
		if (Node->GetValue().Item == Item)
		{
			Node->GetValue().Time = 0.05f;
			bListed = true;
			break;
		}
	}
	if (!bListed)
	{
		FReleasedItem NewReleased;
		NewReleased.Item = Item;
		NewReleased.Time = 0.05f;
		Released.AddTail(NewReleased);
	}

	Item = nullptr;
}

void ULeftHandleComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	for (auto* Node = Released.GetHead(); Node;)
	{
		auto* Next = Node->GetNextNode();
		Node->GetValue().Time -= DeltaTime;
		if (Node->GetValue().Time <= 0.0f)
		{
			Human->GetCapsuleComponent()->GetMoveIgnoreActors().Remove(Node->GetValue().Item);
			Released.RemoveNode(Node);
		}
		Node = Next;
	}

	if (State == LHS_Idle)
	{
		return;
	}

	FVector EyeLocation;
	FRotator EyeRotation;
	Human->GetController()->GetActorEyesViewPoint(EyeLocation, EyeRotation);
	const FVector Up = Human->GetController()->GetActorUpVector();
	const float PassiveDistance = Human->PassiveDistance;

	if (State == LHS_Fly)
	{
		// From where it lies to a point below the eyes
		const FVector CenterOffset = Item->GetRootPrimitive()->Bounds.Origin - Item->GetActorLocation();
		const FVector Target = EyeLocation - Up * PassiveDistance * 0.64f - CenterOffset;
		const FVector ToTarget = Target - Item->GetActorLocation();
		const float Step = DeltaTime * 2000.0f;

		if (ToTarget.Size() <= Step)
		{
			Item->SetActorLocation(Target);
			HeightOffset = 0.0f;
			State = LHS_Rise;
			RiseOffset = PassiveDistance * 0.32f;
		}
		else
		{
			Item->SetActorLocation(Item->GetActorLocation() + ToTarget.GetSafeNormal() * Step);
		}
		return;
	}

	// More than 30 degrees up or down, the item follows the view less and less
	if (EyeRotation.Pitch <= 180.0f)
	{
		if (EyeRotation.Pitch > 30.0f)
		{
			EyeRotation.Pitch = 30.0f + FMath::Pow(EyeRotation.Pitch - 30.0f, 0.85f);
		}
	}
	else if (EyeRotation.Pitch < 330.0f)
	{
		EyeRotation.Pitch = 330.0f - FMath::Pow(330.0f - EyeRotation.Pitch, 0.85f);
	}

	const FFlatHandleData& Handle = Item->FlatComponent->Handle;
	Item->SetActorRotation((EyeRotation.Quaternion() * Handle.Rotation.Quaternion()).Rotator());

	const FBoxSphereBounds& Bounds = Item->GetRootPrimitive()->Bounds;
	const float TopOffset = Bounds.Origin.Z + Bounds.BoxExtent.Z - Item->GetActorLocation().Z;
	const float Height = FMath::Sin(SwayPhase) * 2.0f + KeepHeight - TopOffset + FMath::Sin(WobblePhase) * WobbleAmplitude + HeightOffset;
	const FVector Location = EyeLocation + EyeRotation.Vector() * PassiveDistance + EyeRotation.RotateVector(Handle.Location) + Up * Height;

	switch (State)
	{
	case LHS_Rise:
		if (RiseOffset <= DeltaTime * 800.0f)
		{
			Item->SetActorLocation(Location);
			WobblePhase = 0.0f;
			WobbleAmplitude = 20.0f;
			State = LHS_Wobble;
		}
		else
		{
			RiseOffset -= DeltaTime * 800.0f;
			Item->SetActorLocation(Location - Up * RiseOffset);
		}
		break;

	case LHS_Wobble:
		WobblePhase += DeltaTime * PI * 6.0f;
		if (WobbleAmplitude <= DeltaTime * 80.0f)
		{
			WobblePhase = 0.0f;
			State = LHS_Hold;
		}
		else
		{
			WobbleAmplitude -= DeltaTime * 80.0f;
		}
		Item->SetActorLocation(Location);
		break;

	case LHS_Hold:
		Item->SetActorLocation(Location);
		break;

	case LHS_Lower:
	case LHS_ToInventory:
	{
		const float Step = (State == LHS_Lower ? 200.0f : 400.0f) * DeltaTime;
		if (FMath::Abs(RiseOffset) > Step)
		{
			RiseOffset += RiseOffset < 0.0f ? Step : -Step;
			Item->SetActorLocation(Location - Up * RiseOffset);
		}
		else
		{
			Item->SetActorLocation(Location);
			if (State == LHS_Lower)
			{
				RiseOffset = PassiveDistance * -0.64f - HeightOffset;
				HeightOffset = PassiveDistance * -0.64f;
				State = LHS_ToInventory;
			}
			else
			{
				Human->InventoryComponent->Items[InventorySlot] = Item;
				Item->FlatComponent->SetMode(EFlatMode::FM_Inventory);
				Item = nullptr;
				State = LHS_Idle;
			}
		}
		break;
	}
	}
}
