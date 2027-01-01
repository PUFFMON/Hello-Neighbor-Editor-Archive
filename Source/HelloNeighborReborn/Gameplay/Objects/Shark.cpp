#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Shark.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Water.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/WaterComponent.h"

AShark::AShark()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	WaterComponent->Reaction = EWaterReaction::WR_Ignore;
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->Mode = EFlatMode::FM_Hold;
}

void AShark::BeginPlay()
{
	AFlatActor::BeginPlay();

	m_pWater = NULL;
	m_pHuman = NULL;
	m_fTime = 0.0f;
}

AWater* AShark::FindWater()
{
	for (TGameObjectIterator<AWater> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->GetPrimitiveComponent()->Bounds.GetBox().Intersect(GetPrimitiveComponent()->Bounds.GetBox()) && It->Mode == EWaterMode::WM_Liquid)
		{
			return *It;
		}
	}
	return NULL;
}

FVector AShark::GetRandomLocation()
{
	const FBox Box = m_pWater->GetPrimitiveComponent()->Bounds.GetBox();
	return FVector(UFlatStatics::Random(Box.Min.X, Box.Max.X), UFlatStatics::Random(Box.Min.Y, Box.Max.Y), Box.Max.Z - 50.0f);
}

void AShark::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);

	m_pWater = FindWater();
	if (m_pWater && (FlatComponent->Mode == EFlatMode::FM_Free || FlatComponent->Mode == EFlatMode::FM_Hold))
	{
		if (FlatComponent->Mode != EFlatMode::FM_Hold)
		{
			FlatComponent->SetMode(EFlatMode::FM_Hold);
		}
		bool bHunt = false;
		if (!m_pHuman)
		{
			m_pHuman = AHuman::FindHuman();
		}
		if (m_pHuman)
		{
			// the player over the water, and well inside it (three capsule radii) or at its height: hunted
			const FBox WaterBox = m_pWater->GetPrimitiveComponent()->Bounds.GetBox();
			const FBox HumanBox = m_pHuman->GetCapsuleComponent()->Bounds.GetBox();
			const float fBorder = m_pHuman->GetCapsuleComponent()->GetScaledCapsuleRadius() * -3.0f;
			if (m_pWater->GetPrimitiveComponent()->Bounds.GetBox().IntersectXY(HumanBox) &&
				(WaterBox.ExpandBy(fBorder).IntersectXY(m_pHuman->GetCapsuleComponent()->Bounds.GetBox()) ||
				(m_pHuman->GetCapsuleComponent()->Bounds.GetBox().Min.Z < m_pWater->GetPrimitiveComponent()->Bounds.GetBox().Max.Z &&
				m_pWater->GetPrimitiveComponent()->Bounds.GetBox().Min.Z < m_pHuman->GetCapsuleComponent()->Bounds.GetBox().Max.Z)))
			{
				m_vTarget = m_pHuman->GetActorLocation();
				m_vTarget.Z = m_pWater->GetPrimitiveComponent()->Bounds.GetBox().Max.Z - 5.0f;
				bHunt = true;
			}
		}
		// caught by the inner half of the shark's box (the player not caught already)
		FBox SharkBox = GetPrimitiveComponent()->Bounds.GetBox();
		SharkBox = SharkBox.ExpandBy(-SharkBox.GetSize() * 0.25f);
		if (m_pHuman && m_pHuman->GetState() != 4 && m_pHuman->GetCapsuleComponent()->Bounds.GetBox().Intersect(SharkBox))
		{
			m_pHuman->Die(GetActorLocation());
		}
		if (!m_pHuman || m_pHuman->GetState() != 4)
		{
			// turns to the target, the yaw alone
			FVector vDirection = m_vTarget - GetActorLocation();
			vDirection.Z = 0.0f;
			vDirection.Normalize();
			const FRotator rTarget = vDirection.Rotation();
			const float fDelta = UFlatStatics::DiffAngle(GetActorRotation().Yaw, rTarget.Yaw);
			const float fTurnSpeed = bHunt ? 360.0f : 120.0f;
			if (FMath::Abs(fDelta) >= fTurnSpeed * DeltaSeconds)
			{
				SetActorRotation(FRotator(GetActorRotation().Pitch, GetActorRotation().Yaw + copysignf(1.0f, fDelta) * fTurnSpeed * DeltaSeconds, GetActorRotation().Roll));
			}
			else
			{
				SetActorRotation(FRotator(GetActorRotation().Pitch, rTarget.Yaw, GetActorRotation().Roll));
			}
			// swims forward, 5 below the water's top
			FVector vForward = GetActorRotation().Vector();
			vForward.Z = 0.0f;
			vForward.Normalize();
			const float fSpeed = bHunt ? 600.0f : 300.0f;
			FVector vLocation = GetActorLocation() + vForward * fSpeed * DeltaSeconds;
			vLocation.Z = m_pWater->GetPrimitiveComponent()->Bounds.GetBox().Max.Z - 5.0f;
			SetActorLocation(vLocation);
			// kept within the water (2D)
			const FBox Water = m_pWater->GetPrimitiveComponent()->Bounds.GetBox();
			const FVector vActor = GetActorLocation();
			const FBox Shark = GetPrimitiveComponent()->Bounds.GetBox().ShiftBy(-vActor);
			FVector vInside = vActor;
			if (vActor.X + Shark.Min.X < Water.Min.X)
			{
				vInside.X = Water.Min.X - Shark.Min.X;
			}
			else if (vActor.X + Shark.Max.X > Water.Max.X)
			{
				vInside.X = Water.Max.X - Shark.Max.X;
			}
			if (vActor.Y + Shark.Min.Y < Water.Min.Y)
			{
				vInside.Y = Water.Min.Y - Shark.Min.Y;
			}
			else if (vActor.Y + Shark.Max.Y > Water.Max.Y)
			{
				vInside.Y = Water.Max.Y - Shark.Max.Y;
			}
			SetActorLocation(vInside);
			// a new place to swim to every 2 s (not hunting)
			if (!bHunt)
			{
				m_fTime -= DeltaSeconds;
				if (m_fTime <= 0.0f)
				{
					m_fTime = 2.0f;
					m_vTarget = GetRandomLocation();
				}
			}
		}
	}
}
