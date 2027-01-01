// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/WaterComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Water.h"

UWaterComponent::UWaterComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	Reaction = EWaterReaction::WR_Heavy;
	state = ES_NONE;
	if (AFlatActor* pActor = Cast<AFlatActor>(GetOwner()))
	{
		pActor->FlatComponent->OnChangeModeDelegate.AddUObject(this, &UWaterComponent::OnChangeMode);
	}
}

void UWaterComponent::BeginPlay()
{
	Super::BeginPlay();
	state = ES_NONE;
}

void UWaterComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (state != ES_SWIM || waters.Num() == 0)
	{
		return;
	}
	UPrimitiveComponent* pRoot = GetFlatActor()->GetPrimitiveComponent();
	FBodyInstance* pBody = pRoot->GetBodyInstance();
	const float percent = FMath::Sqrt(DeltaTime * 117.647f);
	const bool bDrifting = Reaction == EWaterReaction::WR_Drifting;
	pRoot->SetLinearDamping(percent * (bDrifting ? 0.5f : 4.0f));
	pRoot->SetAngularDamping(percent * (bDrifting ? 0.5f : 1.0f));

	const FBoxSphereBounds& WaterBounds = waters.Last()->GetRootComponent()->Bounds;
	const float Top = WaterBounds.Origin.Z + WaterBounds.BoxExtent.Z;
	const float Depth = Top - pBody->GetCOMPosition().Z;
	if (bDrifting)
	{
		// Lets the object hang in the water.
		if (Depth > 0.0f)
		{
			if (pBody->bEnableGravity)
			{
				pBody->SetEnableGravity(false);
			}
		}
		else if (!pBody->bEnableGravity)
		{
			pBody->SetEnableGravity(true);
		}
	}
	else if (Depth > 0.0f)
	{
		// Pushed up harder the deeper it is, full from half the depth of the water.
		const float Part = FMath::Min(Depth / ((Top - (WaterBounds.Origin.Z - WaterBounds.BoxExtent.Z)) * 0.5f), 1.0f);
		const float Force = Reaction == EWaterReaction::WR_Floating ? 25.0f : 7.0f;
		pBody->AddImpulse(FVector(0.0f, 0.0f, Part * Force * percent), true);
	}
}

bool UWaterComponent::IsSwimming()
{
	return state == ES_SWIM;
}

void UWaterComponent::LiquidBegin(AWater* pWater)
{
	OnLiquidBeginDelegate.Broadcast(pWater);
	waters.AddUnique(pWater);
	Update(GetFlatActor()->FlatComponent->Mode, EWaterMode::WM_Liquid);
}

void UWaterComponent::LiquidEnd(AWater* pWater)
{
	OnLiquidEndDelegate.Broadcast(pWater);
	waters.Remove(pWater);
	if (waters.Num() == 0)
	{
		Update(GetFlatActor()->FlatComponent->Mode, EWaterMode::WM_Disabled);
	}
}

void UWaterComponent::IceBegin(AWater* pWater)
{
	OnIceBeginDelegate.Broadcast(pWater);
	waters.AddUnique(pWater);
	Update(GetFlatActor()->FlatComponent->Mode, EWaterMode::WM_Ice);
}

void UWaterComponent::IceEnd(AWater* pWater)
{
	OnIceEndDelegate.Broadcast(pWater);
	waters.Remove(pWater);
	if (waters.Num() == 0)
	{
		Update(GetFlatActor()->FlatComponent->Mode, EWaterMode::WM_Disabled);
	}
}

AFlatActor* UWaterComponent::GetFlatActor()
{
	return Cast<AFlatActor>(GetOwner());
}

void UWaterComponent::OnChangeMode(EFlatMode oldMode, EFlatMode newMode)
{
}

void UWaterComponent::Update(EFlatMode flatMode, EWaterMode waterMode)
{
	if (Reaction == EWaterReaction::WR_Ignore)
	{
		return;
	}
	if (waterMode == EWaterMode::WM_Liquid)
	{
		if ((state == ES_NONE && flatMode == EFlatMode::FM_Free) || state == ES_HOLD)
		{
			state = ES_SWIM;
			GetFlatActor()->FlatComponent->SetMode(EFlatMode::FM_Free);
			for (UActorComponent* pComponent : GetFlatActor()->GetComponents())
			{
				if (pComponent)
				{
					pComponent->SetCanEverAffectNavigation(false);
				}
			}
		}
	}
	else if (waterMode == EWaterMode::WM_Ice)
	{
		if ((state == ES_NONE && flatMode == EFlatMode::FM_Free) || state == ES_SWIM)
		{
			state = ES_HOLD;
			GetFlatActor()->FlatComponent->SetMode(EFlatMode::FM_Hold);
		}
	}
	else if (waterMode == EWaterMode::WM_Disabled && state != ES_NONE)
	{
		state = ES_NONE;
		if (flatMode == EFlatMode::FM_Hold || flatMode == EFlatMode::FM_Free)
		{
			GetFlatActor()->FlatComponent->SetMode(EFlatMode::FM_Free);
		}
	}
}
