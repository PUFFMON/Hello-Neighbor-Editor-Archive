#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/OutDoors.h"
#include "AI/Navigation/NavLinkProxy.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AOutDoors::AOutDoors()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	Door1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door1Component"));
	Door1Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	Door1Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Door1Component->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	Door1Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Door2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door2Component"));
	Door2Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
	Door2Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Door2Component->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	Door2Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AOutDoors::BeginPlay()
{
	Super::BeginPlay();
	m_vDoor1Start = Door1Component->GetRelativeTransform().GetLocation();
	m_vDoor2Start = Door2Component->GetRelativeTransform().GetLocation();
	m_fProgress = 1.0f;
	m_nState = 1;
	m_pNavLink = nullptr;
	UpdateNavigation();
}

void AOutDoors::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 3)
	{
		m_fProgress += DeltaSeconds;
		if (m_fProgress < 1.0f)
		{
			Door1Component->SetRelativeLocation(FMath::Lerp(m_vDoor1Start + Door1OpenDelta, m_vDoor1Start, m_fProgress));
			Door2Component->SetRelativeLocation(FMath::Lerp(m_vDoor2Start + Door2OpenDelta, m_vDoor2Start, m_fProgress));
		}
		else
		{
			m_fProgress = 1.0f;
			m_nState = 1;
			Door1Component->SetRelativeLocation(m_vDoor1Start);
			Door2Component->SetRelativeLocation(m_vDoor2Start);
		}
	}
	else if (m_nState == 2)
	{
		m_fProgress -= DeltaSeconds;
		if (m_fProgress > 0.0f)
		{
			Door1Component->SetRelativeLocation(FMath::Lerp(m_vDoor1Start + Door1OpenDelta, m_vDoor1Start, m_fProgress));
			Door2Component->SetRelativeLocation(FMath::Lerp(m_vDoor2Start + Door2OpenDelta, m_vDoor2Start, m_fProgress));
		}
		else
		{
			m_nState = 0;
			m_fProgress = 0.0f;
			Door1Component->SetRelativeLocation(m_vDoor1Start + Door1OpenDelta);
			Door2Component->SetRelativeLocation(m_vDoor2Start + Door2OpenDelta);
			UpdateNavigation();
		}
	}
}

void AOutDoors::UpdateNavigation()
{
	if (m_nState == 0)
	{
		if (!m_pNavLink)
		{
			// the floor 100 in front of the doors (500 down at most): a link through them, 60 to both sides
			FHitResult Hit;
			FCollisionQueryParams Params;
			if (GetWorld()->LineTraceSingleByChannel(Hit, StaticMeshComponent->Bounds.GetBox().GetCenter() + GetActorRotation().Vector() * 100.0f, StaticMeshComponent->Bounds.GetBox().GetCenter() + GetActorRotation().Vector() * 100.0f - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody, Params))
			{
				m_pNavLink = GetWorld()->SpawnActor<ANavLinkProxy>();
				m_pNavLink->GetRootComponent()->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
				// at the bottom of the frame and the doors (the loop starts at Z: only the heights take the doors in)
				FBox Box = StaticMeshComponent->Bounds.GetBox();
				for (int32 i = 2; i < 3; i++)
				{
					Box.Min[i] = FMath::Min(Box.Min[i], Door1Component->Bounds.GetBox().Min[i]);
					Box.Max[i] = FMath::Max(Box.Max[i], Door1Component->Bounds.GetBox().Max[i]);
					Box.Min[i] = FMath::Min(Box.Min[i], Door2Component->Bounds.GetBox().Min[i]);
					Box.Max[i] = FMath::Max(Box.Max[i], Door2Component->Bounds.GetBox().Max[i]);
				}
				FVector Center = Box.GetCenter();
				Center.Z = Box.Min.Z;
				m_pNavLink->SetActorRelativeLocation(StaticMeshComponent->ComponentToWorld.Inverse().TransformPosition(Center));
				m_pNavLink->PointLinks[0].Left = FVector(0.0f, -60.0f, 15.0f);
				m_pNavLink->PointLinks[0].Right = FVector(0.0f, 60.0f, 15.0f);
			}
		}
	}
	else if (m_pNavLink)
	{
		m_pNavLink->Destroy();
		m_pNavLink = NULL;
	}
}
bool AOutDoors::IsClosed()
{
	return m_nState == 1;
}

bool AOutDoors::IsClosing()
{
	return m_nState == 3;
}

bool AOutDoors::IsOpen()
{
	return m_nState == 0;
}

bool AOutDoors::IsOpening()
{
	return m_nState == 2;
}