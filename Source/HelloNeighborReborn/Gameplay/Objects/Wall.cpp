#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Wall.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

AWall::AWall()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->Mode = EFlatMode::FM_Hold;
}

void AWall::BeginPlay()
{
	Super::BeginPlay();
	m_nState = 0;
}

void AWall::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_nState == 1)
	{
		float fStep = DeltaSeconds * 1000.0f;
		if (m_fDistance + fStep > 50.0f)
		{
			fStep = 50.0f - m_fDistance;
		}
		SetActorLocation(GetActorLocation() + m_vDirection * fStep);
		if ((m_fDistance += fStep) >= 50.0f)
		{
			m_nState = 2;
			FlatComponent->SetMode(EFlatMode::FM_Free);
			GetPrimitiveComponent()->GetBodyInstance()->SetLinearVelocity(FVector::ZeroVector, false);
		}
	}
	else if (m_nState == 2)
	{
		m_fTimer -= DeltaSeconds;
		if (m_fTimer <= 0.0f)
		{
			FlatComponent->SetMode(EFlatMode::FM_Delete);
			m_nState = 0;
		}
	}
}

bool AWall::IsTakeable()
{
	return false;
}

void AWall::Drill(const FVector& Direction)
{
	if (FlatComponent->Mode == EFlatMode::FM_Hold)
	{
		m_nState = 1;
		m_vDirection = Direction;
		m_fDistance = 0.0f;
		m_fTimer = 1.0f;
	}
}
