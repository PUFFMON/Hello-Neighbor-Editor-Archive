// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"

UFlatComponent::UFlatComponent()
{
	ItemIcon = LoadObject<UTexture2D>(nullptr, TEXT("Texture'/Game/Gui/Icons/apple.apple'"), nullptr, LOAD_NoWarn | LOAD_Quiet);
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	Mode = EFlatMode::FM_Free;
	Type = EFlatType::FT_Movable;
	Restore = EFlatRestore::FR_Default;

}

AFlatActor* UFlatComponent::GetFlatActor() const
{
	return Cast<AFlatActor>(GetOwner());
}

void UFlatComponent::BeginPlay()
{
	Super::BeginPlay();

	UPrimitiveComponent* Root = GetFlatActor()->GetRootPrimitive();
	DefaultLinearDamping = Root->GetLinearDamping();
	DefaultAngularDamping = Root->GetAngularDamping();
	ThrowDelay = -1.0f;

	TArray<UPrimitiveComponent*> Primitives;
	GetOwner()->GetComponents(Primitives);
	for (UPrimitiveComponent* Primitive : Primitives)
	{
		DefaultAffectNavigation.Add(Primitive, Primitive->CanEverAffectNavigation());
	}

	SetType(Type);
	SetMode(Mode);
}

void UFlatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (PendingMode != EFlatMode::FM_None)
	{
		PendingTime -= DeltaTime;
		if (PendingTime <= 0.0f)
		{
			SetMode(PendingMode);
		}
	}

	if (ThrowDelay > 0.0f)
	{
		ThrowDelay -= DeltaTime;
		if (ThrowDelay <= 0.0f)
		{
			GetFlatActor()->GetRootPrimitive()->GetBodyInstance()->SetLinearVelocity(ThrowVelocity, false);
		}
	}
}

void UFlatComponent::SetType(EFlatType NewType)
{
	UPrimitiveComponent* Root = GetFlatActor()->GetRootPrimitive();

	switch (NewType)
	{
	case EFlatType::FT_Movable:
		Root->SetMobility(EComponentMobility::Movable);
		Root->SetSimulatePhysics(false);
		break;
	case EFlatType::FT_Static:
		Root->SetMobility(EComponentMobility::Static);
		Root->SetSimulatePhysics(false);
		break;
	case EFlatType::FT_Physic:
		Root->SetMobility(EComponentMobility::Movable);
		Root->SetSimulatePhysics(true);
		break;
	}
}

void UFlatComponent::SetMode(EFlatMode NewMode)
{
	const EFlatMode OldMode = Mode;

	if (Mode == EFlatMode::FM_Suspend && NewMode != Mode)
	{
		ReleaseItemsOnTop();
	}

	Mode = NewMode;
	PendingMode = EFlatMode::FM_None;
	ApplyDefaults();

	AFlatActor* FlatActor = GetFlatActor();
	UPrimitiveComponent* Root = FlatActor->GetRootPrimitive();

	switch (Mode)
	{
	case EFlatMode::FM_Delete:
	case EFlatMode::FM_Inventory:
		// Not destroyed, only moved far away
		Root->SetSimulatePhysics(false);
		FlatActor->SetActorLocation(FVector(-999999.0f));
		break;

	case EFlatMode::FM_Fixed:
	case EFlatMode::FM_Attached:
	case EFlatMode::FM_Hold:
	case EFlatMode::FM_Suspend:
		Root->SetSimulatePhysics(false);
		// Up and down again, so the physics body is moved to where the mesh is
		FlatActor->SetActorLocation(FlatActor->GetActorLocation() + FVector(0.0f, 0.0f, 1.0f));
		FlatActor->SetActorLocation(FlatActor->GetActorLocation() - FVector(0.0f, 0.0f, 1.0f));
		break;

	case EFlatMode::FM_HandleHuman:
	case EFlatMode::FM_HandleSosed:
		Root->SetSimulatePhysics(false);
		Root->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Root->SetCanEverAffectNavigation(false);
		WakeNeighbours();
		break;
	}

	OnModeChanged.Broadcast(OldMode, Mode);
}

void UFlatComponent::ApplyDefaults()
{
	UPrimitiveComponent* Root = GetFlatActor()->GetRootPrimitive();

	Root->SetSimulatePhysics(Type == EFlatType::FT_Physic);
	Root->DetachFromParent();
	Root->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Root->SetLinearDamping(DefaultLinearDamping);
	Root->SetAngularDamping(DefaultAngularDamping);
	if (FBodyInstance* Body = Root->GetBodyInstance())
	{
		Body->SetEnableGravity(true);
	}

	for (auto& Pair : DefaultAffectNavigation)
	{
		if (Pair.Key->CanEverAffectNavigation() != Pair.Value)
		{
			Pair.Key->SetCanEverAffectNavigation(Pair.Value);
		}
	}
}

void UFlatComponent::ReleaseItemsOnTop()
{
	UPrimitiveComponent* Root = GetFlatActor()->GetRootPrimitive();
	const FVector Center = Root->Bounds.Origin;
	const FVector Up(0.0f, 0.0f, 2.0f);

	TArray<FHitResult> Hits;
	TArray<AFlatActor*> Items;
	GetWorld()->SweepMultiByChannel(Hits, Center - Up, Center + Up, FQuat::Identity, ECC_Flat, FCollisionShape::MakeBox(Root->Bounds.BoxExtent));

	const float Top = Root->Bounds.Origin.Z + Root->Bounds.BoxExtent.Z;
	const float Bottom = Root->Bounds.Origin.Z - Root->Bounds.BoxExtent.Z;
	for (const FHitResult& Hit : Hits)
	{
		AFlatActor* Item = Cast<AFlatActor>(Hit.GetActor());
		if (Item)
		{
			UPrimitiveComponent* ItemRoot = Item->GetRootPrimitive();
			const float ItemBottom = ItemRoot->Bounds.Origin.Z - ItemRoot->Bounds.BoxExtent.Z;
			if (Top > ItemBottom && Bottom < ItemBottom - 5.0f)
			{
				Items.Add(Item);
			}
		}
	}

	for (AFlatActor* Item : Items)
	{
		Item->FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void UFlatComponent::WakeNeighbours()
{
	UPrimitiveComponent* Root = GetFlatActor()->GetRootPrimitive();

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());
	GetWorld()->OverlapMultiByChannel(Overlaps, Root->Bounds.Origin, FQuat::Identity, ECC_PhysicsBody, FCollisionShape::MakeBox(Root->Bounds.BoxExtent), Params);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Actor = Overlap.GetActor();
		UPrimitiveComponent* ActorRoot = Actor ? Cast<UPrimitiveComponent>(Actor->GetRootComponent()) : nullptr;
		if (ActorRoot && ActorRoot->IsSimulatingPhysics())
		{
			ActorRoot->GetBodyInstance()->WakeInstance();
		}
	}
}
