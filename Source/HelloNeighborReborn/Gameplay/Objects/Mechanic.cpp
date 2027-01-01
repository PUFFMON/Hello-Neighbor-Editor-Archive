#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Sosed/Navigation/NavArea_Mechanic.h"
#include "AI/NavigationOctree.h"

AMechanic::AMechanic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Movable;
	bAffectNavigation = true;
	ActionTime = 1.0f;
	m_nState = 0;
}

void AMechanic::BeginPlay()
{
	AFlatActor::BeginPlay();
	Prepare();
}

void AMechanic::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (m_nState == 1)
	{
		m_fProgress += DeltaSeconds / ActionTime;
		if (m_fProgress >= 1.0f)
		{
			OpenInstantly();
			return;
		}
		SetActorLocation(FMath::Lerp(m_vStartLocation, m_vStartLocation + DeltaLocation, m_fProgress));
		SetActorRotation(FMath::Lerp(m_StartRotation, m_StartRotation + DeltaRotation, m_fProgress));
	}
	else if (m_nState == 2)
	{
		m_fProgress -= DeltaSeconds / ActionTime;
		if (m_fProgress <= 0.0f)
		{
			CloseInstantly();
			return;
		}
		SetActorLocation(FMath::Lerp(m_vStartLocation, m_vStartLocation + DeltaLocation, m_fProgress));
		SetActorRotation(FMath::Lerp(m_StartRotation, m_StartRotation + DeltaRotation, m_fProgress));
	}
	else
	{
		return;
	}
	if (bAffectNavigation)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

void AMechanic::GetNavigationData(FNavigationRelevantData& Data) const
{
	FBox Box = GetComponentsBoundingBox();
	Data.Modifiers.Add(FAreaNavModifier(Box, FTransform::Identity, UNavArea_Mechanic::StaticClass()));
}

FBox AMechanic::GetNavigationBounds() const
{
	return GetComponentsBoundingBox();
}

bool AMechanic::IsNavigationRelevant() const
{
	return bAffectNavigation;
}

void AMechanic::CloseInstantly()
{
	Prepare();
	SetActorLocation(m_vStartLocation);
	SetActorRotation(m_StartRotation);
	m_nState = 3;
	m_fProgress = 0.0f;
	if (bAffectNavigation)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

void AMechanic::OpenInstantly()
{
	Prepare();
	SetActorLocation(m_vStartLocation + DeltaLocation);
	SetActorRotation(m_StartRotation + DeltaRotation);
	m_nState = 4;
	m_fProgress = 1.0f;
	if (bAffectNavigation)
	{
		UNavigationSystem::UpdateActorInNavOctree(*this);
	}
}

void AMechanic::Prepare()
{
	if (m_nState == 0)
	{
		m_vStartLocation = GetActorLocation();
		m_StartRotation = GetActorRotation();
		m_fProgress = 0.0f;
		m_nState = 3;
	}
}

bool AMechanic::IsClosed()
{
	return m_nState == 3;
}

bool AMechanic::IsClosing()
{
	return m_nState == 2 || m_nState == 3;
}

bool AMechanic::IsOpen()
{
	return m_nState == 4;
}