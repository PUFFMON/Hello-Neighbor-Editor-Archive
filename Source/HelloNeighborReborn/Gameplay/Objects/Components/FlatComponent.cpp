// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Gameplay/Sosed/Sosed.h"

UFlatComponent::UFlatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	ItemIcon = Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, TEXT("Texture'/Game/Gui/Icons/apple.apple'")));
	Mode = EFlatMode::FM_Free;
	Type = EFlatType::FT_Movable;
	Restore = EFlatRestore::FR_Never;
	bIgnoreChannelFlat = false;
	defferedVelocityTime = -1.0f;
	defferedAngularVelocityTime = -1.0f;
	OnHitDelegate.AddUObject(this, &UFlatComponent::OnHit);
}

void UFlatComponent::BeginPlay()
{
	Super::BeginPlay();
	AFlatActor* pActor = Cast<AFlatActor>(GetOwner());
	if (!pActor)
	{
		return;
	}
	UPrimitiveComponent* pRoot = pActor->GetPrimitiveComponent();
	if (pRoot)
	{
		defaultLinearDamping = pRoot->GetLinearDamping();
		defaultAngularDamping = pRoot->GetAngularDamping();
	}
	for (int32 i = 0; i < GetOwner()->GetComponents().Num(); i++)
	{
		UPrimitiveComponent* pComponent = Cast<UPrimitiveComponent>(GetOwner()->GetComponents()[FSetElementId::FromInteger(i)]);
		if (pComponent)
		{
			defaultNavAffect.Add(pComponent, pComponent->CanEverAffectNavigation());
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

	if (defferedMode != EFlatMode::FM_None)
	{
		deferredModeTime -= DeltaTime;
		if (deferredModeTime <= 0.0f)
		{
			SetMode(defferedMode);
		}
	}
	if (defferedVelocityTime > 0.0f)
	{
		defferedVelocityTime -= DeltaTime;
		if (defferedVelocityTime <= 0.0f)
		{
			GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetLinearVelocity(defferedVelocity, false);
		}
	}
	if (defferedAngularVelocityTime > 0.0f)
	{
		defferedAngularVelocityTime -= DeltaTime;
		if (defferedAngularVelocityTime <= 0.0f)
		{
			GetFlatActor()->GetPrimitiveComponent()->GetBodyInstance()->SetAngularVelocity(defferedAngularVelocity, false);
		}
	}
}

AFlatActor* UFlatComponent::GetFlatActor()
{
	return Cast<AFlatActor>(GetOwner());
}

void UFlatComponent::CalcAddSon(const FVector& Location, float Yaw)
{
	SosedPoints.Add(FSosedPoint());
	CalcSetSon(Location, Yaw, SosedPoints.Num() - 1);
}

void UFlatComponent::CalcSetSon(const FVector& Location, float Yaw, int32 Index)
{
	SosedPoints[Index].DeltaLocation = GetFlatActor()->GetActorRotation().Quaternion().Inverse().RotateVector(Location - GetFlatActor()->GetActorLocation());
	SosedPoints[Index].DeltaRotationYaw = Yaw - GetFlatActor()->GetActorRotation().Yaw;
}

FVector UFlatComponent::CalcSonLocation(int32 Index)
{
	return GetOwner()->GetActorLocation() + GetOwner()->GetActorRotation().RotateVector(SosedPoints[Index].DeltaLocation);
}

FVector UFlatComponent::CalcSonLocation(ASosed* pSosed, int32 Index)
{
	FVector vLocation = CalcSonLocation(Index);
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
	OnWillChangeModeDelegate.Broadcast(OldMode, NewMode);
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

	defferedMode = EFlatMode::FM_None;
	LikeFree();
	switch (Mode)
	{
	case EFlatMode::FM_Delete:
	case EFlatMode::FM_Inventory:
		GetFlatActor()->GetPrimitiveComponent()->SetSimulatePhysics(false);
		GetFlatActor()->SetActorLocation(FVector(-99999.0f, -99999.0f, -99999.0f), false, nullptr, ETeleportType::TeleportPhysics);
		break;
	case EFlatMode::FM_Fixed: case EFlatMode::FM_Suspend: case EFlatMode::FM_Hold:
	case EFlatMode::FM_FixedNoCollision: case EFlatMode::FM_HoldNoCollision:
		{
			UPrimitiveComponent* pPC = GetFlatActor()->GetPrimitiveComponent();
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
			pPC->SetSimulatePhysics(false);
			pPC->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
			pPC->SetCanEverAffectNavigation(false);
			WakeupNeighbors();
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
	OnChangeModeDelegate.Broadcast(OldMode, Mode);
}

void UFlatComponent::LikeFree()
{
	AFlatActor* pActor = Cast<AFlatActor>(GetOwner());
	UPrimitiveComponent* pComponent = pActor ? pActor->GetPrimitiveComponent() : nullptr;
	if (!pComponent)
	{
		return;
	}
	pComponent->SetSimulatePhysics(Type == EFlatType::FT_Physic);
	pComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	pComponent->SetLinearDamping(defaultLinearDamping);
	pComponent->SetAngularDamping(defaultAngularDamping);
	pComponent->GetBodyInstance()->SetEnableGravity(true);
	pComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Block);
	for (auto& Pair : defaultNavAffect)
	{
		if (Pair.Key && Pair.Key->CanEverAffectNavigation() != Pair.Value)
		{
			Pair.Key->SetCanEverAffectNavigation(Pair.Value);
		}
	}
}

void UFlatComponent::WakeupNeighbors()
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

void UFlatComponent::SetType(EFlatType eType)
{
	AFlatActor* pActor = Cast<AFlatActor>(GetOwner());
	UPrimitiveComponent* pComponent = pActor ? pActor->GetPrimitiveComponent() : nullptr;
	if (!pComponent)
	{
		return;
	}
	switch (eType)
	{
	case EFlatType::FT_Movable:
		pComponent->SetMobility(EComponentMobility::Movable);
		pComponent->SetSimulatePhysics(false);
		break;
	case EFlatType::FT_Static:
		pComponent->SetMobility(EComponentMobility::Static);
		pComponent->SetSimulatePhysics(false);
		break;
	case EFlatType::FT_Physic:
		pComponent->SetMobility(EComponentMobility::Movable);
		pComponent->SetSimulatePhysics(true);
		break;
	default:
		break;
	}
	Type = eType;
}

void UFlatComponent::SetFlatType(EFlatType NewType)
{
	SetType(NewType);
}

void UFlatComponent::SetDefferedMode(EFlatMode newMode, float time)
{
	defferedMode = newMode;
	deferredModeTime = time;
}

void UFlatComponent::SetDefferedVelocity(const FVector& velocity, float time)
{
	defferedVelocity = velocity;
	defferedVelocityTime = time;
}

void UFlatComponent::SetDefferedAngularVelocity(const FVector& velocity, float time)
{
	defferedAngularVelocity = velocity;
	defferedAngularVelocityTime = time;
}

int32 UFlatComponent::CalcNearSon(ASosed* pSosed)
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
		float fDistance = (pSosed->GetActorLocation() - CalcSonLocation(i)).Size2D();
		if (nClosest < 0 || fDistance < fClosest)
		{
			fClosest = fDistance;
			nClosest = i;
		}
	}
	return nClosest;
}

FVector UFlatComponent::CalcSonLocation(ASosed* pSosed)
{
	int32 nIndex = CalcNearSon(pSosed);
	if (nIndex >= 0)
	{
		return CalcSonLocation(pSosed, nIndex);
	}
	return GetOwner()->GetActorLocation();
}

float UFlatComponent::CalcSonRotationYaw(int32 Index)
{
	return GetOwner()->GetActorRotation().Yaw + SosedPoints[Index].DeltaRotationYaw;
}

float UFlatComponent::CalcSonRotationYaw(ASosed* pSosed)
{
	int32 nIndex = CalcNearSon(pSosed);
	if (nIndex >= 0)
	{
		return CalcSonRotationYaw(nIndex);
	}
	return 0.0f;
}

#if WITH_EDITOR
void UFlatComponent::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property)
	{
		if (e.Property->GetFName() == TEXT("Type"))
		{
			SetType(Type);
		}
		else if (e.Property->GetFName() == TEXT("Mode"))
		{
			SetMode(Mode);
		}
	}
	Super::PostEditChangeProperty(e);
}

#endif
