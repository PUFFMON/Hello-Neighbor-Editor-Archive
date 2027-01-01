#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/WaterComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Objects/Water.h"

UWaterComponent::UWaterComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	Reaction = EWaterReaction::WR_Heavy;
	if (GetOwner())
	{
		Cast<AFlatActor>(GetOwner())->FlatComponent->OnModeChanged.AddUObject(this, &UWaterComponent::OnChangeMode);
	}
}

void UWaterComponent::BeginPlay()
{
	Super::BeginPlay();
	m_nState = 0;
}

void UWaterComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (m_nState == 2)
	{
		float fSpeed = FMath::Sqrt(DeltaTime / 0.0085f);
		if (Reaction == EWaterReaction::WR_Drifting)
		{
			Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetRootComponent())->SetLinearDamping(fSpeed * 0.5f);
			Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetRootComponent())->SetAngularDamping(fSpeed * 0.5f);
		}
		else
		{
			Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetRootComponent())->SetLinearDamping(fSpeed * 4.0f);
			Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetRootComponent())->SetAngularDamping(fSpeed);
		}
		if (Reaction == EWaterReaction::WR_Drifting)
		{
			// no gravity below the surface
			UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetRootComponent());
			if (m_Waters.Last()->GetRootComponent()->Bounds.GetBox().Max.Z <= pPrimitive->GetBodyInstance()->GetCOMPosition().Z)
			{
				if (!GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->bEnableGravity)
				{
					GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetEnableGravity(true);
				}
			}
			else if (GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->bEnableGravity)
			{
				GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetEnableGravity(false);
			}
		}
		else
		{
			// pushed up below the surface, the deeper the more (up to half its height)
			UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetRootComponent());
			if (pPrimitive->GetBodyInstance()->GetCOMPosition().Z < m_Waters.Last()->GetRootComponent()->Bounds.GetBox().Max.Z)
			{
				UPrimitiveComponent* pFlatPrimitive = GetFlatActor()->GetPrimitiveComponent();
				float fTop = m_Waters.Last()->GetRootComponent()->Bounds.GetBox().Max.Z;
				FBox Box = GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox();
				float fDepth = FMath::Min((fTop - pFlatPrimitive->GetBodyInstance()->GetCOMPosition().Z) / ((Box.Max.Z - Box.Min.Z) * 0.5f), 1.0f);
				GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->AddImpulse(FVector(0.0f, 0.0f, fDepth * (Reaction == EWaterReaction::WR_Floating ? 25.0f : 7.0f) * fSpeed), true);
			}
		}
	}
}

AFlatActor* UWaterComponent::GetFlatActor()
{
	return Cast<AFlatActor>(GetOwner());
}

void UWaterComponent::JoinWater(AWater* pWater)
{
	OnWaterIn.Broadcast(pWater);
	m_Waters.AddUnique(pWater);
	Update(Cast<AFlatActor>(GetOwner())->FlatComponent->Mode, EWaterMode::WM_Liquid);
}

void UWaterComponent::LeaveWater(AWater* pWater)
{
	OnWaterOut.Broadcast(pWater);
	m_Waters.Remove(pWater);
	if (m_Waters.Num() > 0)
	{
		Update(Cast<AFlatActor>(GetOwner())->FlatComponent->Mode, m_Waters.Last()->Mode);
	}
	else
	{
		Update(Cast<AFlatActor>(GetOwner())->FlatComponent->Mode, EWaterMode::WM_Disabled);
	}
}

void UWaterComponent::IceEnter(AWater* pWater)
{
	OnIceIn.Broadcast(pWater);
	m_Waters.AddUnique(pWater);
	Update(Cast<AFlatActor>(GetOwner())->FlatComponent->Mode, EWaterMode::WM_Ice);
}

void UWaterComponent::IceExit(AWater* pWater)
{
	OnIceOut.Broadcast(pWater);
	m_Waters.Remove(pWater);
	if (m_Waters.Num() > 0)
	{
		Update(Cast<AFlatActor>(GetOwner())->FlatComponent->Mode, m_Waters.Last()->Mode);
	}
	else
	{
		Update(Cast<AFlatActor>(GetOwner())->FlatComponent->Mode, EWaterMode::WM_Disabled);
	}
}

void UWaterComponent::Update(EFlatMode FlatMode, EWaterMode WaterMode)
{
	if (Reaction == EWaterReaction::WR_Ignore)
	{
		return;
	}
	if (WaterMode == EWaterMode::WM_Liquid)
	{
		if ((m_nState == 0 && FlatMode == EFlatMode::FM_Free) || m_nState == 1)
		{
			m_nState = 2;
			GetFlatActor()->FlatComponent->SetMode(EFlatMode::FM_Free);
			for (int32 i = 0; i < Cast<AFlatActor>(GetOwner())->GetComponents().Num(); i++)
			{
				UPrimitiveComponent* pPrimitive = Cast<UPrimitiveComponent>(Cast<AFlatActor>(GetOwner())->GetComponents()[FSetElementId::FromInteger(i)]);
				if (pPrimitive)
				{
					pPrimitive->SetCanEverAffectNavigation(false);
				}
			}
		}
	}
	else if (WaterMode == EWaterMode::WM_Ice)
	{
		if ((m_nState == 0 && FlatMode == EFlatMode::FM_Free) || m_nState == 2)
		{
			m_nState = 1;
			GetFlatActor()->FlatComponent->SetMode(EFlatMode::FM_Hold);
		}
	}
	else if (WaterMode == EWaterMode::WM_Disabled)
	{
		if (m_nState == 1 || m_nState == 2)
		{
			m_nState = 0;
			if (FlatMode == EFlatMode::FM_Hold || FlatMode == EFlatMode::FM_Free)
			{
				GetFlatActor()->FlatComponent->SetMode(EFlatMode::FM_Free);
			}
		}
	}
}

void UWaterComponent::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (m_Waters.Num() > 0)
	{
		Update(NewMode, m_Waters.Last()->Mode);
	}
	else
	{
		Update(NewMode, EWaterMode::WM_Disabled);
	}
}
