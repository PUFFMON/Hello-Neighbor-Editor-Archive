// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/WaterComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Water.h"

UWaterComponent::UWaterComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	Reaction = EWaterReaction::WR_Heavy;
}

void UWaterComponent::BeginPlay()
{
	Super::BeginPlay();

	State = WAS_Dry;
}

void UWaterComponent::EnterWater(AWater* Water)
{
	OnEnterWater.Broadcast(Water);
	Waters.AddUnique(Water);
	React(CastChecked<AFlatActor>(GetOwner())->FlatComponent->Mode, EWaterMode::WM_Liquid);
}

void UWaterComponent::EnterIce(AWater* Water)
{
	OnEnterIce.Broadcast(Water);
	Waters.AddUnique(Water);
	React(CastChecked<AFlatActor>(GetOwner())->FlatComponent->Mode, EWaterMode::WM_Ice);
}

void UWaterComponent::LeaveWater(AWater* Water)
{
	OnLeaveWater.Broadcast(Water);
	RemoveWater(Water);
}

void UWaterComponent::LeaveIce(AWater* Water)
{
	OnLeaveIce.Broadcast(Water);
	RemoveWater(Water);
}

void UWaterComponent::RemoveWater(AWater* Water)
{
	Waters.Remove(Water);
	const EFlatMode FlatMode = CastChecked<AFlatActor>(GetOwner())->FlatComponent->Mode;
	React(FlatMode, Waters.Num() > 0 ? Waters.Last()->Mode : EWaterMode::WM_Disabled);
}

void UWaterComponent::React(EFlatMode FlatMode, EWaterMode WaterMode)
{
	if (Reaction == EWaterReaction::WR_Ignore)
	{
		return;
	}

	AFlatActor* Item = CastChecked<AFlatActor>(GetOwner());
	const bool bFreeAndDry = State == WAS_Dry && FlatMode == EFlatMode::FM_Free;
	switch (WaterMode)
	{
	case EWaterMode::WM_Liquid:
		if (bFreeAndDry || State == WAS_Frozen)
		{
			State = WAS_Swimming;
			Item->FlatComponent->SetMode(EFlatMode::FM_Free);
			TArray<UPrimitiveComponent*> Primitives;
			Item->GetComponents(Primitives);
			for (UPrimitiveComponent* Primitive : Primitives)
			{
				Primitive->SetCanEverAffectNavigation(false);
			}
		}
		break;

	case EWaterMode::WM_Ice:
		if (bFreeAndDry || State == WAS_Swimming)
		{
			State = WAS_Frozen;
			Item->FlatComponent->SetMode(EFlatMode::FM_Hold);
		}
		break;

	case EWaterMode::WM_Disabled:
		if (State == WAS_Frozen || State == WAS_Swimming)
		{
			State = WAS_Dry;
			if (FlatMode == EFlatMode::FM_Free || FlatMode == EFlatMode::FM_Hold)
			{
				Item->FlatComponent->SetMode(EFlatMode::FM_Free);
			}
		}
		break;
	}
}

void UWaterComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (State != WAS_Swimming)
	{
		return;
	}

	UPrimitiveComponent* Root = CastChecked<AFlatActor>(GetOwner())->GetRootPrimitive();
	const float Scale = FMath::Sqrt(DeltaTime * 117.647f);
	if (Reaction == EWaterReaction::WR_Drifting)
	{
		Root->SetLinearDamping(Scale * 0.5f);
		Root->SetAngularDamping(Scale * 0.5f);
	}
	else
	{
		Root->SetLinearDamping(Scale * 4.0f);
		Root->SetAngularDamping(Scale);
	}
	if (Waters.Num() == 0)
	{
		return;
	}

	const FBoxSphereBounds WaterBounds = Waters.Last()->GetRootComponent()->Bounds;
	const float Depth = WaterBounds.Origin.Z + WaterBounds.BoxExtent.Z - Root->GetBodyInstance()->GetCOMPosition().Z;
	if (Reaction == EWaterReaction::WR_Drifting)
	{
		const bool bGravity = Depth <= 0.0f;
		if (Root->GetBodyInstance()->bEnableGravity != bGravity)
		{
			Root->GetBodyInstance()->SetEnableGravity(bGravity);
		}
	}
	else if (Depth > 0.0f)
	{
		const float Lift = FMath::Min(Depth / Root->Bounds.BoxExtent.Z, 1.0f) * (Reaction == EWaterReaction::WR_Floating ? 25.0f : 7.0f);
		Root->GetBodyInstance()->AddImpulse(FVector(0.0f, 0.0f, Lift * Scale), true);
	}
}
