#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Sosed/Sosed.h"

UFlatComponent::UFlatComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	ItemIcon = Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), NULL, TEXT("Texture'/Game/Gui/Icons/apple.apple'")));
	Mode = EFlatMode::FM_Free;
	Type = EFlatType::FT_Movable;
	Restore = EFlatRestore::FR_Default;
	bIgnorePawns = false;
	OnFlatHit.AddUObject(this, &UFlatComponent::OnHit);
}

void UFlatComponent::BeginPlay()
{
	Super::BeginPlay();

	m_fLinearDamping = GetFlatActor()->GetPrimitiveComponent()->GetLinearDamping();
	m_fAngularDamping = GetFlatActor()->GetPrimitiveComponent()->GetAngularDamping();
	m_fPendingLinearVelocityTime = -1.0f;
	m_fPendingAngularVelocityTime = -1.0f;
	for (int32 i = 0; i < GetOwner()->GetComponents().Num(); i++)
	{
		UPrimitiveComponent* pPC = Cast<UPrimitiveComponent>(GetOwner()->GetComponents()[FSetElementId::FromInteger(i)]);
		if (pPC)
		{
			m_AffectNavigation.Add(pPC, pPC->CanEverAffectNavigation());
		}
	}
	SetType(Type);
	SetMode(Mode);
	if (Mode == EFlatMode::FM_SosedBelt)
	{
		ASosed::FindSosed()->TakeObject(ESosedSocket::SS_Belt, GetFlatActor());
	}
}

void UFlatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (m_ePendingMode != EFlatMode::FM_None)
	{
		m_fPendingModeTime -= DeltaTime;
		if (m_fPendingModeTime <= 0.0f)
		{
			SetMode(m_ePendingMode);
		}
	}
	if (m_fPendingLinearVelocityTime > 0.0f)
	{
		m_fPendingLinearVelocityTime -= DeltaTime;
		if (m_fPendingLinearVelocityTime <= 0.0f)
		{
			GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetLinearVelocity(m_vPendingLinearVelocity, false);
		}
	}
	if (m_fPendingAngularVelocityTime > 0.0f)
	{
		m_fPendingAngularVelocityTime -= DeltaTime;
		if (m_fPendingAngularVelocityTime <= 0.0f)
		{
			GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetAngularVelocity(m_vPendingAngularVelocity, false);
		}
	}
}

AFlatActor* UFlatComponent::GetFlatActor()
{
	return Cast<AFlatActor>(GetOwner());
}

void UFlatComponent::BuildSosedPoint(const FVector& Location, float Yaw)
{
	SosedPoints.Add(FSosedPoint());
	CalcSosedPoint(Location, Yaw, SosedPoints.Num() - 1);
}

void UFlatComponent::CalcSosedPoint(const FVector& Location, float Yaw, int32 Index)
{
	SosedPoints[Index].DeltaLocation = GetFlatActor()->GetActorRotation().Quaternion().Inverse().RotateVector(Location - GetFlatActor()->GetActorLocation());
	SosedPoints[Index].DeltaRotationYaw = Yaw - GetFlatActor()->GetActorRotation().Yaw;
}

FVector UFlatComponent::CalcTargetLocation(int32 Index)
{
	return GetOwner()->GetActorLocation() + GetOwner()->GetActorRotation().RotateVector(SosedPoints[Index].DeltaLocation);
}

FVector UFlatComponent::CalcTargetFloor(ASosed* pSosed, int32 Index)
{
	FVector vLocation = CalcTargetLocation(Index);
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());
	Params.AddIgnoredActor(pSosed);
	if (GetWorld()->LineTraceSingleByChannel(Hit, vLocation, vLocation - FVector(0.0f, 0.0f, pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()), ECC_PhysicsBody, Params))
	{
		vLocation.Z = Hit.ImpactPoint.Z + pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	}
	return vLocation;
}

void UFlatComponent::OnHit(AActor* pOtherActor, const FVector& NormalImpulse, const FHitResult& Hit)
{
	if (Mode == EFlatMode::FM_Suspend)
	{
		SetMode(EFlatMode::FM_Free);
	}
}

void UFlatComponent::SetMode(EFlatMode NewMode)
{
	const EFlatMode OldMode = Mode;
	Mode = NewMode;
	OnModeSet.Broadcast(OldMode, NewMode);

	TArray<AFlatActor*> Suspended;
	if (OldMode == EFlatMode::FM_Suspend && NewMode != EFlatMode::FM_Suspend)
	{
		const FCollisionShape Shape = FCollisionShape::MakeBox(GetFlatActor()->GetPrimitiveComponent()->Bounds.BoxExtent);
		TArray<FHitResult> Hits;
		const FVector End = GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() + FVector(0.0f, 0.0f, 2.0f);
		const FVector Start = GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox().GetCenter() - FVector(0.0f, 0.0f, 2.0f);
		if (GetWorld()->SweepMultiByChannel(Hits, Start, End, FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, Shape))
		{
			for (int32 i = 0; i < Hits.Num(); i++)
			{
				if (Hits[i].GetActor())
				{
					AFlatActor* pFlat = Cast<AFlatActor>(Hits[i].GetActor());
					if (pFlat && pFlat->FlatComponent->Mode == EFlatMode::FM_Suspend &&
						GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox().Max.Z > pFlat->GetPrimitiveComponent()->Bounds.GetBox().Min.Z &&
						GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox().Min.Z < pFlat->GetPrimitiveComponent()->Bounds.GetBox().Max.Z + 5.0f)
					{
						Suspended.Add(pFlat);
					}
				}
			}
		}
	}

	m_ePendingMode = EFlatMode::FM_None;
	LoadDefaultPhysics();
	switch (Mode)
	{
	case EFlatMode::FM_Delete:
	case EFlatMode::FM_Inventory:
		if (GetFlatActor()->GetPrimitiveComponent()->Mobility != EComponentMobility::Movable) GetFlatActor()->GetPrimitiveComponent()->SetMobility(EComponentMobility::Movable);
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(false);
		GetFlatActor()->SetActorLocation(FVector(-999999.0f, -999999.0f, -999999.0f));
		break;
	case EFlatMode::FM_Fixed: case EFlatMode::FM_Suspend: case EFlatMode::FM_Hold:
	case EFlatMode::FM_FixedNoCollision: case EFlatMode::FM_HoldNoCollision:
		{
			UPrimitiveComponent* pPC = GetFlatActor()->GetPrimitiveComponent();
			if (pPC->Mobility != EComponentMobility::Movable) pPC->SetMobility(EComponentMobility::Movable);
			pPC->SetSimulatePhysics(false);
			if (Mode == EFlatMode::FM_FixedNoCollision || Mode == EFlatMode::FM_HoldNoCollision)
			{
				pPC->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
				pPC->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
			}
			GetFlatActor()->SetActorLocation(GetFlatActor()->GetActorLocation() + FVector(0.0f, 0.0f, 1.0f));
			GetFlatActor()->SetActorLocation(GetFlatActor()->GetActorLocation() - FVector(0.0f, 0.0f, 1.0f));
		}
		break;
	case EFlatMode::FM_HumanHand:
	case EFlatMode::FM_SosedHand:
	case EFlatMode::FM_SosedBelt:
		{
			UPrimitiveComponent* pPC = GetFlatActor()->GetPrimitiveComponent();
			if (pPC->Mobility != EComponentMobility::Movable) pPC->SetMobility(EComponentMobility::Movable);
			pPC->SetSimulatePhysics(false);
			pPC->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
			pPC->SetCanEverAffectNavigation(false);
			WakeNeighbours();
		}
		break;
	}
	if (Suspended.Num() > 0 && Mode == EFlatMode::FM_Free)
	{
		for (int32 i = 0; i < Suspended.Num(); i++)
		{
			Suspended[i]->FlatComponent->SetMode(EFlatMode::FM_Free);
			Suspended[i]->GetPrimitiveComponent()->WakeRigidBody();
		}
		FVector Location = GetFlatActor()->GetActorLocation();
		Location.Z += 5.0f;
		GetFlatActor()->SetActorLocation(Location);
	}
	OnModeChanged.Broadcast(OldMode, Mode);
}

void UFlatComponent::LoadDefaultPhysics()
{
	if (Type == EFlatType::FT_Physic)
	{
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(true);
	}
	else
	{
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(false);
	}
	GetFlatActor()->GetPrimitiveComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetFlatActor()->GetPrimitiveComponent()->SetLinearDamping(m_fLinearDamping);
	GetFlatActor()->GetPrimitiveComponent()->SetAngularDamping(m_fAngularDamping);
	GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetEnableGravity(true);
	GetFlatActor()->GetPrimitiveComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Block);
	for (auto& Pair : m_AffectNavigation)
	{
		if (Pair.Key->CanEverAffectNavigation() != Pair.Value)
		{
			Pair.Key->SetCanEverAffectNavigation(Pair.Value);
		}
	}
}

void UFlatComponent::WakeNeighbours()
{
	if (GetFlatActor()->GetPrimitiveComponent())
	{
		const FBox Box = GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox();
		const FCollisionShape Shape = FCollisionShape::MakeBox(Box.GetExtent());
		TArray<FOverlapResult> Overlaps;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(GetFlatActor());
		if (GetWorld()->OverlapMultiByChannel(Overlaps, GetFlatActor()->GetPrimitiveComponent()->Bounds.GetBox().GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_PhysicsBody, Shape, Params))
		{
			for (int32 i = 0; i < Overlaps.Num(); i++)
			{
				if (Overlaps[i].Actor.Get())
				{
					UPrimitiveComponent* pPC = Cast<UPrimitiveComponent>(Overlaps[i].Actor.Get()->GetRootComponent());
					if (pPC && pPC->IsSimulatingPhysics())
					{
						pPC->GetBodyInstance()->WakeInstance();
					}
				}
			}
		}
	}
}

void UFlatComponent::SetType(EFlatType NewType)
{
	switch (NewType)
	{
	case EFlatType::FT_Movable:
		GetFlatActor()->GetPrimitiveComponent()->SetMobility(EComponentMobility::Movable);
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(false);
		break;
	case EFlatType::FT_Static:
		GetFlatActor()->GetPrimitiveComponent()->SetMobility(EComponentMobility::Static);
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(false);
		break;
	case EFlatType::FT_Physic:
		GetFlatActor()->GetPrimitiveComponent()->SetMobility(EComponentMobility::Movable);
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(true);
		break;
	default:
		check(false);
		break;
	}
}

int32 UFlatComponent::CalcClosestPoint(ASosed* pSosed)
{
	if (SosedPoints.Num() < 1)
	{
		return -1;
	}
	if (SosedPoints.Num() == 1)
	{
		return 0;
	}
	int32 nClosest = -1;
	float fClosest = 0.0f;
	for (int32 i = 0; i < SosedPoints.Num(); i++)
	{
		float fDistance = (pSosed->GetActorLocation() - CalcTargetLocation(i)).Size2D();
		if (nClosest < 0 || fDistance < fClosest)
		{
			fClosest = fDistance;
			nClosest = i;
		}
	}
	return nClosest;
}

FVector UFlatComponent::CalcTargetLocation(ASosed* pSosed)
{
	int32 nIndex = CalcClosestPoint(pSosed);
	if (nIndex >= 0)
	{
		return CalcTargetFloor(pSosed, nIndex);
	}
	return GetOwner()->GetActorLocation();
}

float UFlatComponent::CalcTargetYaw(int32 Index)
{
	return GetOwner()->GetActorRotation().Yaw + SosedPoints[Index].DeltaRotationYaw;
}

float UFlatComponent::CalcTargetYaw(ASosed* pSosed)
{
	int32 nIndex = CalcClosestPoint(pSosed);
	if (nIndex >= 0)
	{
		return CalcTargetYaw(nIndex);
	}
	return 0.0f;
}